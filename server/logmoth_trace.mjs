// server/logmoth_trace.mjs
// Opt-in server-side tracing for Voice Vocal Studio (Node.js standard library only).
// Reads LOGMOTH_INSTANCE_URL and LOGMOTH_INGEST_KEY at call time, server-side only.
// Missing or invalid settings make tracing a no-op with no network calls.

import { randomUUID } from 'node:crypto';
import { performance } from 'node:perf_hooks';

export const LOGMOTH_NAMESPACE = 'agent_traces';
export const DEMO_PROMPT = 'Say hello in one short sentence.';
export const DEMO_RESPONSE = 'Hello from Voice Vocal Studio. This is a fixed synthetic trace sample.';

const LOGMOTH_HOST_SUFFIX = '.logmoth.sh';
const MAX_IDEMPOTENCY_KEY_BYTES = 128;
const MAX_EVENT_BYTES = 10 * 1024 * 1024;

const DEFAULTS = {
  flushIntervalMs: 250,
  maxBatchEvents: 200,
  maxBatchBytes: 1024 * 1024,
  maxQueueEvents: 10000,
  maxQueueBytes: 32 * 1024 * 1024,
  maxAttempts: 4,
  requestTimeoutMs: 10000,
  retryBaseDelayMs: 200,
  retryMaxDelayMs: 5000,
  maxRetryAfterMs: 30000,
};

function roundMs(value) {
  return Math.round(value * 1000) / 1000;
}

function shortString(value, fallback, maxLength) {
  if (typeof value !== 'string') return fallback;
  const cleaned = value.replace(/[\x00-\x1f\x7f]+/g, ' ').trim();
  if (!cleaned) return fallback;
  return cleaned.length > maxLength ? cleaned.slice(0, maxLength) : cleaned;
}

function sanitizeSteps(steps) {
  if (!Array.isArray(steps)) return [];
  const result = [];
  for (const step of steps.slice(0, 20)) {
    if (!step || typeof step !== 'object') continue;
    const item = {
      name: shortString(step.name, 'step', 64) || 'step',
      status: shortString(step.status, 'unknown', 32) || 'unknown',
    };
    if (Number.isFinite(step.duration_ms) && step.duration_ms >= 0) {
      item.duration_ms = roundMs(step.duration_ms);
    }
    result.push(item);
  }
  return result;
}

export function validateLogmothOrigin(raw) {
  if (typeof raw !== 'string') return null;
  const trimmed = raw.trim();
  if (!trimmed) return null;
  const authorityMatch = /^([a-zA-Z][a-zA-Z0-9+.-]*):\/\/([^/?#]*)/.exec(trimmed);
  if (!authorityMatch || authorityMatch[1].toLowerCase() !== 'https') return null;
  const authority = authorityMatch[2];
  if (!authority || authority.includes('@') || authority.includes(':')) return null;
  let url;
  try {
    url = new URL(trimmed);
  } catch {
    return null;
  }
  if (url.protocol !== 'https:') return null;
  if (url.username || url.password || url.port) return null;
  if (url.pathname !== '/' || url.search || url.hash) return null;
  const host = url.hostname.toLowerCase();
  if (!host.endsWith(LOGMOTH_HOST_SUFFIX)) return null;
  const label = host.slice(0, -LOGMOTH_HOST_SUFFIX.length);
  if (!/^[a-z0-9](?:[a-z0-9-]{0,61}[a-z0-9])?$/.test(label)) return null;
  return `https://${host}`;
}

function getHeader(headers, name) {
  if (!headers) return null;
  if (typeof headers.get === 'function') return headers.get(name);
  const lower = name.toLowerCase();
  for (const [key, value] of Object.entries(headers)) {
    if (key.toLowerCase() === lower) return Array.isArray(value) ? value[0] : value;
  }
  return null;
}

function parseRetryAfter(value, nowMs) {
  if (value === null || value === undefined) return null;
  const text = String(value).trim();
  if (!text) return null;
  if (/^\d+$/.test(text)) return Number(text) * 1000;
  const timestamp = Date.parse(text);
  if (Number.isNaN(timestamp)) return null;
  return Math.max(0, timestamp - nowMs);
}

function parseReceipt(bodyText, count) {
  let data;
  try {
    data = JSON.parse(String(bodyText));
  } catch {
    return null;
  }
  if (!data || typeof data !== 'object') return null;
  if (typeof data.accepted !== 'number' || data.accepted !== count) return null;
  if (!Array.isArray(data.events) || data.events.length !== count) return null;
  const eventIds = [];
  let duplicates = 0;
  for (const item of data.events) {
    if (!item || typeof item !== 'object') return null;
    if (typeof item.event_id !== 'string' || item.event_id.length === 0) return null;
    eventIds.push(item.event_id);
    if (item.duplicate === true) duplicates++;
  }
  return { eventIds, duplicates };
}

async function defaultTransport({ url, method, headers, body, timeoutMs }) {
  const response = await fetch(url, {
    method,
    headers,
    body,
    redirect: 'manual',
    signal: AbortSignal.timeout(timeoutMs),
  });
  const text = await response.text();
  const headerObject = {};
  for (const [key, value] of response.headers.entries()) {
    headerObject[key.toLowerCase()] = value;
  }
  return { status: response.status, headers: headerObject, body: text };
}

export function createLogmothTracer(options = {}) {
  const num = (value, fallback) => (Number.isFinite(value) && value > 0 ? value : fallback);
  const env = options.env && typeof options.env === 'object' ? options.env : {};
  const transport = typeof options.transport === 'function' ? options.transport : defaultTransport;
  const sleep = typeof options.sleep === 'function'
    ? options.sleep
    : (ms) => new Promise((resolve) => setTimeout(resolve, ms));
  const makeId = typeof options.randomUUID === 'function' ? options.randomUUID : randomUUID;
  const nowDate = () => {
    const value = typeof options.now === 'function' ? options.now() : Date.now();
    return value instanceof Date ? value : new Date(value);
  };

  const flushIntervalMs = num(options.flushIntervalMs, DEFAULTS.flushIntervalMs);
  const maxBatchEvents = Math.floor(num(options.maxBatchEvents, DEFAULTS.maxBatchEvents));
  const maxBatchBytes = num(options.maxBatchBytes, DEFAULTS.maxBatchBytes);
  const maxQueueEvents = Math.floor(num(options.maxQueueEvents, DEFAULTS.maxQueueEvents));
  const maxQueueBytes = num(options.maxQueueBytes, DEFAULTS.maxQueueBytes);
  const maxAttempts = Math.max(1, Math.floor(num(options.maxAttempts, DEFAULTS.maxAttempts)));
  const requestTimeoutMs = num(options.requestTimeoutMs, DEFAULTS.requestTimeoutMs);
  const retryBaseDelayMs = num(options.retryBaseDelayMs, DEFAULTS.retryBaseDelayMs);
  const retryMaxDelayMs = num(options.retryMaxDelayMs, DEFAULTS.retryMaxDelayMs);
  const maxRetryAfterMs = num(options.maxRetryAfterMs, DEFAULTS.maxRetryAfterMs);

  const origin = validateLogmothOrigin(env.LOGMOTH_INSTANCE_URL);
  const rawIngestKey = env.LOGMOTH_INGEST_KEY;
  const ingestKey = typeof rawIngestKey === 'string' ? rawIngestKey.trim() : '';
  let disabledReason = null;
  if (!origin) disabledReason = 'missing_or_invalid_instance_url';
  else if (!ingestKey) disabledReason = 'missing_ingest_key';
  else if (/[\s\x00-\x1f\x7f]/.test(ingestKey)) disabledReason = 'invalid_ingest_key';
  const enabled = disabledReason === null;

  const stats = {
    deliveredBatches: 0,
    accepted: 0,
    duplicates: 0,
    retries: 0,
    rateLimited: 0,
    failedBatches: 0,
    rejectedBatches: 0,
    dropped: {
      queueFull: 0,
      queueBytes: 0,
      tooLarge: 0,
      serializeFailed: 0,
      deliveryFailed: 0,
      closed: 0,
    },
    lastError: null,
    eventIds: [],
  };

  const queue = [];
  let queuedBytes = 0;
  let inflightEvents = 0;
  let inflightBytes = 0;
  let timer = null;
  let drainPromise = null;
  let closed = false;

  function makeIdempotencyKey(requestId) {
    const id = String(makeId());
    const prefix = /^[A-Za-z0-9_.:-]{1,64}$/.test(requestId) ? `${requestId}:` : '';
    const key = `${prefix}${id}`;
    return Buffer.byteLength(key, 'utf8') <= MAX_IDEMPOTENCY_KEY_BYTES ? key : id;
  }

  function scheduleTimer() {
    if (timer !== null || closed) return;
    timer = setTimeout(() => {
      timer = null;
      startDrain();
    }, flushIntervalMs);
    if (typeof timer.unref === 'function') timer.unref();
  }

  function clearTimer() {
    if (timer !== null) {
      clearTimeout(timer);
      timer = null;
    }
  }

  function record(meta = {}) {
    if (!enabled) return null;
    if (closed) {
      stats.dropped.closed++;
      return null;
    }
    try {
      const requestId = shortString(meta.requestId, '', 200);
      if (!requestId) return null;
      const operation = shortString(meta.operation, 'server_call', 64) || 'server_call';
      const status = shortString(meta.status, 'ok', 32) || 'ok';
      const durationMs = Number.isFinite(meta.durationMs) && meta.durationMs >= 0
        ? roundMs(meta.durationMs)
        : 0;
      const attrs = {
        service: 'voice-vocal-studio',
        request_id: requestId,
        operation,
        status,
        duration_ms: durationMs,
      };
      const model = shortString(meta.model, '', 64);
      if (model) attrs.model = model;
      const trace = { steps: sanitizeSteps(meta.steps) };
      if (meta.includeContent === true && meta.safeContent && typeof meta.safeContent === 'object') {
        if (typeof meta.safeContent.prompt === 'string') trace.prompt = meta.safeContent.prompt;
        if (typeof meta.safeContent.response === 'string') trace.response = meta.safeContent.response;
      }
      const idempotencyKey = makeIdempotencyKey(requestId);
      const event = {
        ts: nowDate().toISOString(),
        idempotency_key: idempotencyKey,
        attrs,
        payloads: { trace },
      };
      const line = JSON.stringify(event);
      const eventBytes = Buffer.byteLength(line, 'utf8');
      if (eventBytes > MAX_EVENT_BYTES) {
        stats.dropped.tooLarge++;
        return null;
      }
      const bytes = eventBytes + 1;
      if (queue.length + inflightEvents + 1 > maxQueueEvents) {
        stats.dropped.queueFull++;
        return null;
      }
      if (queuedBytes + inflightBytes + bytes > maxQueueBytes) {
        stats.dropped.queueBytes++;
        return null;
      }
      queue.push({ line, bytes, idempotencyKey, requestId });
      queuedBytes += bytes;
      scheduleTimer();
      if (queue.length >= maxBatchEvents || queuedBytes >= maxBatchBytes) startDrain();
      return { idempotencyKey, requestId };
    } catch {
      stats.dropped.serializeFailed++;
      stats.lastError = 'record_failed';
      return null;
    }
  }

  function takeBatch() {
    const entries = [];
    let bytes = 0;
    while (queue.length > 0) {
      const next = queue[0];
      if (entries.length > 0 && (entries.length >= maxBatchEvents || bytes + next.bytes > maxBatchBytes)) break;
      entries.push(queue.shift());
      bytes += next.bytes;
      if (entries.length >= maxBatchEvents || bytes >= maxBatchBytes) break;
    }
    queuedBytes -= bytes;
    inflightEvents += entries.length;
    inflightBytes += bytes;
    const body = Buffer.from(`${entries.map((entry) => entry.line).join('\n')}\n`, 'utf8');
    return { entries, bytes, body };
  }

  function failBatch(batch, reason) {
    stats.failedBatches++;
    stats.dropped.deliveryFailed += batch.entries.length;
    stats.lastError = reason;
  }

  function backoffDelay(attempt) {
    return Math.min(retryMaxDelayMs, retryBaseDelayMs * 2 ** (attempt - 1));
  }

  async function sendBatch(batch) {
    const count = batch.entries.length;
    const url = `${origin}/v1/ns/${LOGMOTH_NAMESPACE}/events:batch`;
    try {
      for (let attempt = 1; attempt <= maxAttempts; attempt++) {
        let response = null;
        try {
          response = await transport({
            url,
            method: 'POST',
            headers: {
              Authorization: `Bearer ${ingestKey}`,
              'Content-Type': 'application/x-ndjson',
            },
            body: batch.body,
            timeoutMs: requestTimeoutMs,
          });
        } catch {
          response = null;
        }
        if (!response) {
          if (attempt < maxAttempts) {
            stats.retries++;
            await sleep(backoffDelay(attempt));
            continue;
          }
          failBatch(batch, 'transport_error');
          return;
        }
        const status = Number(response.status);
        if (status === 200) {
          const parsed = parseReceipt(response.body, count);
          if (parsed) {
            stats.accepted += count;
            stats.duplicates += parsed.duplicates;
            stats.deliveredBatches++;
            for (const eventId of parsed.eventIds) {
              stats.eventIds.push(eventId);
              if (stats.eventIds.length > 1000) stats.eventIds.shift();
            }
            return;
          }
          if (attempt < maxAttempts) {
            stats.retries++;
            await sleep(backoffDelay(attempt));
            continue;
          }
          failBatch(batch, 'malformed_receipt');
          return;
        }
        if (status === 429) {
          stats.rateLimited++;
          if (attempt < maxAttempts) {
            const retryAfterMs = parseRetryAfter(getHeader(response.headers, 'retry-after'), nowDate().getTime());
            if (retryAfterMs !== null && retryAfterMs > maxRetryAfterMs) {
              failBatch(batch, 'retry_after_too_long');
              return;
            }
            stats.retries++;
            await sleep(retryAfterMs !== null ? retryAfterMs : backoffDelay(attempt));
            continue;
          }
          failBatch(batch, 'rate_limited');
          return;
        }
        if (status === 408 || status === 500 || status === 502 || status === 503 || status === 504) {
          if (attempt < maxAttempts) {
            stats.retries++;
            await sleep(backoffDelay(attempt));
            continue;
          }
          failBatch(batch, `http_${status}`);
          return;
        }
        if (status >= 300 && status < 400) {
          stats.rejectedBatches++;
          failBatch(batch, 'redirect_refused');
          return;
        }
        stats.rejectedBatches++;
        failBatch(batch, `http_${Number.isFinite(status) ? status : 'unknown'}`);
        return;
      }
    } catch {
      failBatch(batch, 'internal_error');
    } finally {
      inflightEvents -= count;
      inflightBytes -= batch.bytes;
    }
  }

  async function drainQueue() {
    while (queue.length > 0) {
      const batch = takeBatch();
      await sendBatch(batch);
    }
  }

  function startDrain() {
    if (drainPromise) return drainPromise;
    clearTimer();
    drainPromise = drainQueue()
      .catch(() => {
        stats.lastError = 'drain_failed';
      })
      .finally(() => {
        drainPromise = null;
        if (queue.length > 0 && !closed) scheduleTimer();
      });
    return drainPromise;
  }

  function makeReceipt() {
    return {
      enabled,
      accepted: stats.accepted,
      duplicates: stats.duplicates,
      failedBatches: stats.failedBatches,
      rejectedBatches: stats.rejectedBatches,
      eventIds: stats.eventIds.slice(),
    };
  }

  async function flush() {
    if (!enabled) return makeReceipt();
    clearTimer();
    const pending = startDrain();
    if (pending) {
      try {
        await pending;
      } catch {
        // Failures are isolated and counted in stats.
      }
    }
    return makeReceipt();
  }

  async function close() {
    closed = true;
    clearTimer();
    if (!enabled) return makeReceipt();
    const pending = startDrain();
    if (pending) {
      try {
        await pending;
      } catch {
        // Failures are isolated and counted in stats.
      }
    }
    return makeReceipt();
  }

  function getStats() {
    return {
      enabled,
      disabledReason,
      queue: { events: queue.length, bytes: queuedBytes },
      inflight: { events: inflightEvents, bytes: inflightBytes },
      deliveredBatches: stats.deliveredBatches,
      accepted: stats.accepted,
      duplicates: stats.duplicates,
      retries: stats.retries,
      rateLimited: stats.rateLimited,
      failedBatches: stats.failedBatches,
      rejectedBatches: stats.rejectedBatches,
      dropped: { ...stats.dropped },
      lastError: stats.lastError,
    };
  }

  return { enabled, disabledReason, namespace: LOGMOTH_NAMESPACE, record, flush, close, getStats };
}

export async function traceModelCall(tracer, meta = {}, run) {
  if (!tracer || typeof tracer.record !== 'function') {
    throw new TypeError('traceModelCall needs a tracer from createLogmothTracer');
  }
  if (typeof run !== 'function') {
    throw new TypeError('traceModelCall needs an async call function');
  }
  const requestId = typeof meta.requestId === 'string' && meta.requestId.length > 0
    ? meta.requestId
    : randomUUID();
  const operation = shortString(meta.operation, 'model_call', 64) || 'model_call';
  const started = performance.now();
  try {
    const result = await run();
    const durationMs = roundMs(performance.now() - started);
    const steps = Array.isArray(meta.steps)
      ? meta.steps
      : [{ name: operation, status: 'ok', duration_ms: durationMs }];
    tracer.record({
      requestId,
      operation,
      model: meta.model,
      status: 'ok',
      durationMs,
      steps,
      includeContent: meta.includeContent === true,
      safeContent: meta.safeContent,
    });
    return result;
  } catch (error) {
    const durationMs = roundMs(performance.now() - started);
    const steps = Array.isArray(meta.steps)
      ? meta.steps
      : [{ name: operation, status: 'error', duration_ms: durationMs }];
    tracer.record({
      requestId,
      operation,
      model: meta.model,
      status: 'error',
      durationMs,
      steps,
      includeContent: false,
    });
    throw error;
  }
}

export function createSyntheticModelCall() {
  return async function syntheticModelCall(prompt) {
    if (prompt !== DEMO_PROMPT) {
      throw new Error('Unsupported synthetic prompt');
    }
    return DEMO_RESPONSE;
  };
}

export async function runSyntheticServerCall(options = {}) {
  const env = options.env && typeof options.env === 'object' ? options.env : process.env;
  const tracerOptions = { ...(options.tracerOptions || {}), env };
  if (typeof options.transport === 'function') tracerOptions.transport = options.transport;
  const tracer = createLogmothTracer(tracerOptions);
  const requestId = typeof options.requestId === 'string' && options.requestId.length > 0
    ? options.requestId
    : randomUUID();
  const call = createSyntheticModelCall();
  const result = await traceModelCall(tracer, {
    requestId,
    operation: 'synthetic_model_call',
    model: 'voice-vocal-studio-demo',
    steps: [
      { name: 'prepare_sample_prompt', status: 'ok' },
      { name: 'synthetic_model_call', status: 'ok' },
    ],
    includeContent: options.includeContent === true,
    safeContent: options.safeContent,
  }, () => call(DEMO_PROMPT));
  return { tracer, requestId, result };
}
