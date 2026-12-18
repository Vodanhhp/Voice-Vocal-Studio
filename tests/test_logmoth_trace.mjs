#!/usr/bin/env node
// tests/test_logmoth_trace.mjs
// Offline check: node tests/test_logmoth_trace.mjs
// Developer live check: node tests/test_logmoth_trace.mjs --live
//
// Offline mode uses only a fake transport and synthetic data.
// Live mode sends one fixed synthetic sample trace and never prints keys or raw responses.

import assert from 'node:assert/strict';
import { randomUUID } from 'node:crypto';
import {
  createLogmothTracer,
  traceModelCall,
  runSyntheticServerCall,
  validateLogmothOrigin,
  LOGMOTH_NAMESPACE,
  DEMO_PROMPT,
  DEMO_RESPONSE,
} from '../server/logmoth_trace.mjs';

const FAKE_ORIGIN = 'https://voice-demo.logmoth.sh';
const FAKE_INGEST_KEY = 'lm_ingest_offline_test_key_not_real';
const FAKE_READ_KEY = 'lm_read_offline_test_key_not_real';
const INGEST_PATH = `/v1/ns/${LOGMOTH_NAMESPACE}/events:batch`;
const QUERY_PATH = `/v1/ns/${LOGMOTH_NAMESPACE}/query`;

function syntheticConfig() {
  return {
    LOGMOTH_INSTANCE_URL: FAKE_ORIGIN,
    LOGMOTH_INGEST_KEY: FAKE_INGEST_KEY,
  };
}

function createFakeTransport(handler) {
  const requests = [];
  async function transport(request) {
    requests.push(request);
    return handler(request, requests.length - 1);
  }
  transport.requests = requests;
  return transport;
}

function okReceipt(count, prefix) {
  const events = [];
  for (let i = 0; i < count; i++) {
    events.push({
      event_id: `${prefix}_${i}`,
      committed_at: new Date().toISOString(),
      duplicate: false,
    });
  }
  return {
    status: 200,
    headers: { 'content-type': 'application/json' },
    body: JSON.stringify({ accepted: count, events }),
  };
}

function ndjsonLines(body) {
  const text = Buffer.isBuffer(body) ? body.toString('utf8') : String(body);
  return text.split('\n').filter((line) => line.length > 0).map((line) => JSON.parse(line));
}

function waitUntil(predicate, timeoutMs) {
  return new Promise((resolve, reject) => {
    const deadline = Date.now() + timeoutMs;
    const poll = () => {
      if (predicate()) {
        resolve();
        return;
      }
      if (Date.now() >= deadline) {
        reject(new Error('Timed out waiting for condition'));
        return;
      }
      setTimeout(poll, 5);
    };
    poll();
  });
}

async function liveFetchTransport({ url, method, headers, body, timeoutMs }) {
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

async function queryTraceEvent({ origin, readKey, requestId, transport }) {
  const validated = validateLogmothOrigin(origin);
  if (!validated) throw new Error('Invalid instance origin for query');
  if (typeof readKey !== 'string' || !readKey) throw new Error('Missing read key');
  const queryBody = JSON.stringify({
    where: [{ attr: 'request_id', eq: requestId }],
    include: { attrs: '*', payloads: ['trace'] },
    page_size: 5,
  });
  return transport({
    url: `${validated}${QUERY_PATH}`,
    method: 'POST',
    headers: {
      Authorization: `Bearer ${readKey}`,
      'Content-Type': 'application/json',
    },
    body: queryBody,
    timeoutMs: 10000,
  });
}

function verifyQueryResponse(response, expected) {
  if (!response) return { verified: false, reason: 'no_response' };
  if (response.status === 404) return { verified: false, reason: 'not_found' };
  if (response.status >= 300 && response.status < 400) return { verified: false, reason: 'redirect_refused' };
  if (response.status !== 200) return { verified: false, reason: `http_${response.status}` };
  let data;
  try {
    data = JSON.parse(String(response.body));
  } catch {
    return { verified: false, reason: 'bad_json' };
  }
  const events = Array.isArray(data && data.events) ? data.events : [];
  const match = events.find((event) => {
    if (!event || typeof event !== 'object') return false;
    if (event.event_id !== expected.expectedEventId) return false;
    if (!event.attrs || event.attrs.request_id !== expected.requestId) return false;
    const trace = event.payloads && event.payloads.trace;
    if (!trace || typeof trace !== 'object') return false;
    if (trace.prompt !== expected.expectedPrompt) return false;
    if (trace.response !== expected.expectedResponse) return false;
    if (!Array.isArray(trace.steps)) return false;
    return true;
  });
  if (!match) return { verified: false, reason: 'no_matching_event' };
  return { verified: true, eventId: match.event_id };
}

const offlineChecks = [];
function check(name, fn) {
  offlineChecks.push({ name, fn });
}

check('validates instance origin (https, one label under logmoth.sh, no credentials, port or path)', async () => {
  assert.equal(validateLogmothOrigin('https://demo-voice.logmoth.sh'), 'https://demo-voice.logmoth.sh');
  assert.equal(validateLogmothOrigin('https://demo-voice.logmoth.sh/'), 'https://demo-voice.logmoth.sh');
  const bad = [
    'http://demo-voice.logmoth.sh',
    'https://a.b.logmoth.sh',
    'https://demo-voice.logmoth.sh/path',
    'https://demo-voice.logmoth.sh?x=1',
    'https://user:pass@demo-voice.logmoth.sh',
    'https://demo-voice.logmoth.sh:8443',
    'https://logmoth.com',
    'https://demo-voice.logmoth.com',
    'https://-bad.logmoth.sh',
    'not a url',
    '',
    null,
  ];
  for (const value of bad) {
    assert.equal(validateLogmothOrigin(value), null, `expected rejection for ${String(value)}`);
  }
});

check('sends nothing without configuration (missing settings mean no work)', async () => {
  const fake = createFakeTransport(() => okReceipt(1, 'evt_never'));
  const variants = [
    {},
    { LOGMOTH_INSTANCE_URL: FAKE_ORIGIN },
    { LOGMOTH_INGEST_KEY: FAKE_INGEST_KEY },
    { LOGMOTH_INSTANCE_URL: 'http://demo-voice.logmoth.sh', LOGMOTH_INGEST_KEY: FAKE_INGEST_KEY },
  ];
  for (const env of variants) {
    const tracer = createLogmothTracer({ env, transport: fake, flushIntervalMs: 5 });
    assert.equal(tracer.enabled, false);
    assert.equal(tracer.record({ requestId: 'req-off', operation: 'noop', status: 'ok', durationMs: 1 }), null);
    const receipt = await tracer.flush();
    assert.equal(receipt.accepted, 0);
    assert.deepEqual(receipt.eventIds, []);
    await tracer.close();
  }
  assert.equal(fake.requests.length, 0);
});

check('sends a two-event NDJSON batch to events:batch with correlation, trace payload and per-event keys', async () => {
  const canaryPrompt = 'SENSITIVE_PROMPT_CANARY_DO_NOT_SEND';
  const canaryResponse = 'SENSITIVE_RESPONSE_CANARY_DO_NOT_SEND';
  const fake = createFakeTransport(() => okReceipt(2, 'evt_two'));
  const tracer = createLogmothTracer({
    env: syntheticConfig(),
    transport: fake,
    flushIntervalMs: 60000,
  });
  const requestId = 'req_7f3c9a2e-1';
  const result = await traceModelCall(tracer, {
    requestId,
    operation: 'synthetic_model_call',
    model: 'voice-vocal-studio-demo',
    includeContent: false,
    safeContent: { prompt: canaryPrompt, response: canaryResponse },
  }, async () => DEMO_RESPONSE);
  assert.equal(result, DEMO_RESPONSE);
  assert.equal(fake.requests.length, 0, 'logging must not be awaited in the request path');

  tracer.record({
    requestId,
    operation: 'post_process_step',
    status: 'ok',
    durationMs: 12.5,
    steps: [{ name: 'normalize', status: 'ok', duration_ms: 12.5, secret: canaryPrompt }],
    safeContent: { prompt: canaryPrompt, response: canaryResponse },
    headers: { authorization: 'Bearer SENSITIVE_HEADER_CANARY' },
    error: 'SENSITIVE_ERROR_CANARY',
  });
  assert.equal(fake.requests.length, 0, 'record must only enqueue');

  const receipt = await tracer.flush();
  assert.equal(receipt.accepted, 2);
  assert.equal(receipt.eventIds.length, 2);
  assert.equal(fake.requests.length, 1);

  const request = fake.requests[0];
  assert.equal(request.url, `${FAKE_ORIGIN}${INGEST_PATH}`);
  assert.equal(request.method, 'POST');
  assert.equal(request.headers.Authorization, `Bearer ${FAKE_INGEST_KEY}`);
  assert.equal(request.headers['Content-Type'], 'application/x-ndjson');
  assert.ok(Number.isFinite(request.timeoutMs) && request.timeoutMs > 0);

  const lines = ndjsonLines(request.body);
  assert.equal(lines.length, 2);
  for (const event of lines) {
    assert.equal(typeof event.ts, 'string');
    assert.ok(!Number.isNaN(Date.parse(event.ts)));
    assert.equal(event.attrs.request_id, requestId);
    assert.equal(typeof event.attrs.operation, 'string');
    assert.equal(typeof event.attrs.status, 'string');
    assert.equal(typeof event.attrs.duration_ms, 'number');
    assert.ok(Number.isFinite(event.attrs.duration_ms));
    assert.equal(event.payloads.trace !== undefined, true);
    assert.ok(Array.isArray(event.payloads.trace.steps));
    assert.equal(typeof event.idempotency_key, 'string');
    assert.ok(event.idempotency_key.length > 0 && event.idempotency_key.length <= 128);
  }
  assert.equal(lines[0].attrs.model, 'voice-vocal-studio-demo');
  assert.equal(typeof lines[0].attrs.duration_ms, 'number');
  assert.notEqual(lines[0].idempotency_key, lines[1].idempotency_key);
  assert.equal(lines[0].payloads.trace.prompt, undefined);
  assert.equal(lines[0].payloads.trace.response, undefined);
  assert.equal(lines[1].payloads.trace.steps[0].secret, undefined);

  const bodyText = Buffer.isBuffer(request.body) ? request.body.toString('utf8') : String(request.body);
  for (const canary of [
    canaryPrompt,
    canaryResponse,
    'SENSITIVE_HEADER_CANARY',
    'SENSITIVE_ERROR_CANARY',
    FAKE_INGEST_KEY,
  ]) {
    assert.ok(!bodyText.includes(canary), `batch body must not include ${canary}`);
  }
  await tracer.close();
});

check('excludes raw content by default and sends only separate sanitized content on explicit opt-in', async () => {
  const fake = createFakeTransport(() => okReceipt(1, 'evt_optin'));
  const tracer = createLogmothTracer({
    env: syntheticConfig(),
    transport: fake,
    flushIntervalMs: 60000,
  });
  tracer.record({
    requestId: 'req-optin',
    operation: 'reviewed_call',
    status: 'ok',
    durationMs: 3,
    includeContent: true,
    safeContent: {
      prompt: DEMO_PROMPT,
      response: DEMO_RESPONSE,
      rawPrompt: 'RAW_CANARY_DO_NOT_SEND',
    },
  });
  const receipt = await tracer.flush();
  assert.equal(receipt.accepted, 1);
  const bodyText = fake.requests[0].body.toString('utf8');
  assert.ok(!bodyText.includes('RAW_CANARY_DO_NOT_SEND'));
  const [event] = ndjsonLines(fake.requests[0].body);
  assert.equal(event.payloads.trace.prompt, DEMO_PROMPT);
  assert.equal(event.payloads.trace.response, DEMO_RESPONSE);
  assert.equal(typeof event.payloads.trace.steps, 'object');
  await tracer.close();
});

check('preserves call behavior and errors without leaking raw error text', async () => {
  const fake = createFakeTransport(() => okReceipt(1, 'evt_err'));
  const tracer = createLogmothTracer({
    env: syntheticConfig(),
    transport: fake,
    flushIntervalMs: 60000,
  });
  const boom = new Error('SECRET_ERROR_CANARY');
  let caught = null;
  try {
    await traceModelCall(tracer, {
      requestId: 'req-error',
      operation: 'failing_call',
      includeContent: true,
      safeContent: { prompt: 'SAFE_PROMPT_SHOULD_NOT_APPEAR_ON_ERROR' },
    }, async () => {
      throw boom;
    });
  } catch (error) {
    caught = error;
  }
  assert.equal(caught, boom);
  const receipt = await tracer.flush();
  assert.equal(receipt.accepted, 1);
  const bodyText = fake.requests[0].body.toString('utf8');
  assert.ok(!bodyText.includes('SECRET_ERROR_CANARY'));
  assert.ok(!bodyText.includes('SAFE_PROMPT_SHOULD_NOT_APPEAR_ON_ERROR'));
  const [event] = ndjsonLines(fake.requests[0].body);
  assert.equal(event.attrs.status, 'error');
  assert.equal(typeof event.attrs.duration_ms, 'number');
  assert.ok(Array.isArray(event.payloads.trace.steps));
  await tracer.close();
});

check('honors 429 Retry-After, reuses identical NDJSON bytes and keys, and bounds retries', async () => {
  const sleeps = [];
  const fake = createFakeTransport((request, index) => {
    if (index === 0) {
      return { status: 429, headers: { 'Retry-After': '1' }, body: 'slow down' };
    }
    return okReceipt(2, 'evt_retry');
  });
  const tracer = createLogmothTracer({
    env: syntheticConfig(),
    transport: fake,
    flushIntervalMs: 60000,
    sleep: async (ms) => {
      sleeps.push(ms);
    },
  });
  tracer.record({ requestId: 'req-rate', operation: 'step_a', status: 'ok', durationMs: 1 });
  tracer.record({ requestId: 'req-rate', operation: 'step_b', status: 'ok', durationMs: 2 });
  const receipt = await tracer.flush();
  assert.equal(receipt.accepted, 2);
  assert.equal(fake.requests.length, 2);
  assert.equal(Buffer.compare(fake.requests[0].body, fake.requests[1].body), 0);
  assert.equal(fake.requests[0].headers.Authorization, fake.requests[1].headers.Authorization);
  assert.equal(fake.requests[0].url, fake.requests[1].url);
  const keysFirst = ndjsonLines(fake.requests[0].body).map((event) => event.idempotency_key);
  const keysSecond = ndjsonLines(fake.requests[1].body).map((event) => event.idempotency_key);
  assert.deepEqual(keysSecond, keysFirst);
  assert.equal(keysFirst.length, 2);
  assert.notEqual(keysFirst[0], keysFirst[1]);
  assert.equal(sleeps.length, 1);
  assert.equal(sleeps[0], 1000);
  const stats = tracer.getStats();
  assert.equal(stats.rateLimited, 1);
  assert.equal(stats.retries, 1);
  await tracer.close();

  const alwaysLimited = createFakeTransport(() => ({
    status: 429,
    headers: { 'Retry-After': '0' },
    body: 'slow down',
  }));
  const bounded = createLogmothTracer({
    env: syntheticConfig(),
    transport: alwaysLimited,
    flushIntervalMs: 60000,
    maxAttempts: 4,
    sleep: async () => {},
  });
  bounded.record({ requestId: 'req-limited', operation: 'step', status: 'ok', durationMs: 1 });
  const boundedReceipt = await bounded.flush();
  assert.equal(alwaysLimited.requests.length, 4);
  assert.equal(boundedReceipt.accepted, 0);
  assert.equal(boundedReceipt.failedBatches, 1);
  const boundedStats = bounded.getStats();
  assert.equal(boundedStats.rateLimited, 4);
  assert.equal(boundedStats.retries, 3);
  assert.equal(boundedStats.dropped.deliveryFailed, 1);
  assert.equal(boundedStats.lastError, 'rate_limited');
  await bounded.close();
});

check('flushes on timer and on close without blocking the call path', async () => {
  const fakeTimer = createFakeTransport(() => okReceipt(1, 'evt_timer'));
  const timerTracer = createLogmothTracer({
    env: syntheticConfig(),
    transport: fakeTimer,
    flushIntervalMs: 15,
  });
  timerTracer.record({ requestId: 'req-timer', operation: 'timer_step', status: 'ok', durationMs: 1 });
  await waitUntil(() => fakeTimer.requests.length === 1, 1000);
  assert.equal(timerTracer.getStats().accepted, 1);
  await timerTracer.close();

  const fakeClose = createFakeTransport(() => okReceipt(1, 'evt_close'));
  const closeTracer = createLogmothTracer({
    env: syntheticConfig(),
    transport: fakeClose,
    flushIntervalMs: 60000,
  });
  closeTracer.record({ requestId: 'req-close', operation: 'close_step', status: 'ok', durationMs: 1 });
  assert.equal(fakeClose.requests.length, 0);
  const receipt = await closeTracer.close();
  assert.equal(receipt.accepted, 1);
  assert.equal(fakeClose.requests.length, 1);
  assert.equal(closeTracer.record({ requestId: 'req-after', operation: 'late', status: 'ok', durationMs: 1 }), null);
  assert.equal(closeTracer.getStats().dropped.closed, 1);
});

check('refuses redirects and keeps safe drop counts for queue bounds', async () => {
  const fakeRedirect = createFakeTransport(() => ({
    status: 302,
    headers: { location: 'https://other.logmoth.sh/' },
    body: '',
  }));
  const redirectTracer = createLogmothTracer({
    env: syntheticConfig(),
    transport: fakeRedirect,
    flushIntervalMs: 60000,
  });
  redirectTracer.record({ requestId: 'req-redirect', operation: 'step', status: 'ok', durationMs: 1 });
  const redirectReceipt = await redirectTracer.flush();
  assert.equal(fakeRedirect.requests.length, 1);
  assert.equal(redirectReceipt.accepted, 0);
  assert.equal(redirectReceipt.rejectedBatches, 1);
  assert.equal(redirectTracer.getStats().lastError, 'redirect_refused');
  assert.equal(redirectTracer.getStats().dropped.deliveryFailed, 1);
  await redirectTracer.close();

  const fakeQueue = createFakeTransport(() => okReceipt(1, 'evt_queue'));
  const queueTracer = createLogmothTracer({
    env: syntheticConfig(),
    transport: fakeQueue,
    flushIntervalMs: 60000,
    maxQueueEvents: 1,
  });
  assert.ok(queueTracer.record({ requestId: 'req-q1', operation: 'step', status: 'ok', durationMs: 1 }));
  assert.equal(queueTracer.record({ requestId: 'req-q2', operation: 'step', status: 'ok', durationMs: 1 }), null);
  assert.equal(queueTracer.getStats().dropped.queueFull, 1);
  const queueReceipt = await queueTracer.flush();
  assert.equal(queueReceipt.accepted, 1);
  assert.equal(ndjsonLines(fakeQueue.requests[0].body).length, 1);
  await queueTracer.close();
});

check('queries with the separate read key and verifies event identity and sample payload', async () => {
  const expectedEventId = 'evt_opaque_9f8e7d6c5b4a';
  const requestId = 'req-query-42';
  const matchingEvent = {
    event_id: expectedEventId,
    ts: '2026-12-18T00:00:00.000Z',
    attrs: {
      request_id: requestId,
      operation: 'synthetic_model_call',
      status: 'ok',
      duration_ms: 5,
    },
    payloads: {
      trace: {
        steps: [{ name: 'synthetic_model_call', status: 'ok', duration_ms: 5 }],
        prompt: DEMO_PROMPT,
        response: DEMO_RESPONSE,
      },
    },
  };
  const queryFake = createFakeTransport(() => ({
    status: 200,
    headers: { 'content-type': 'application/json' },
    body: JSON.stringify({ events: [matchingEvent], next_cursor: null }),
  }));
  assert.notEqual(FAKE_READ_KEY, FAKE_INGEST_KEY);
  const response = await queryTraceEvent({
    origin: FAKE_ORIGIN,
    readKey: FAKE_READ_KEY,
    requestId,
    transport: queryFake,
  });
  assert.equal(queryFake.requests.length, 1);
  const request = queryFake.requests[0];
  assert.equal(request.url, `${FAKE_ORIGIN}${QUERY_PATH}`);
  assert.equal(request.method, 'POST');
  assert.equal(request.headers.Authorization, `Bearer ${FAKE_READ_KEY}`);
  assert.notEqual(request.headers.Authorization, `Bearer ${FAKE_INGEST_KEY}`);
  assert.equal(request.headers['Content-Type'], 'application/json');
  assert.deepEqual(JSON.parse(request.body), {
    where: [{ attr: 'request_id', eq: requestId }],
    include: { attrs: '*', payloads: ['trace'] },
    page_size: 5,
  });
  const outcome = verifyQueryResponse(response, {
    expectedEventId,
    requestId,
    expectedPrompt: DEMO_PROMPT,
    expectedResponse: DEMO_RESPONSE,
  });
  assert.equal(outcome.verified, true);
  assert.equal(outcome.eventId, expectedEventId);
});

check('rejects mismatched query results (event_id, request_id, payload, missing data)', async () => {
  const expectedEventId = 'evt_opaque_9f8e7d6c5b4a';
  const requestId = 'req-query-42';
  const baseEvent = {
    event_id: expectedEventId,
    ts: '2026-12-18T00:00:00.000Z',
    attrs: { request_id: requestId },
    payloads: {
      trace: {
        steps: [{ name: 'synthetic_model_call', status: 'ok', duration_ms: 5 }],
        prompt: DEMO_PROMPT,
        response: DEMO_RESPONSE,
      },
    },
  };
  const expected = {
    expectedEventId,
    requestId,
    expectedPrompt: DEMO_PROMPT,
    expectedResponse: DEMO_RESPONSE,
  };
  const makeTransport = (events) => createFakeTransport(() => ({
    status: 200,
    headers: { 'content-type': 'application/json' },
    body: JSON.stringify({ events, next_cursor: null }),
  }));

  const wrongEventId = makeTransport([{ ...baseEvent, event_id: 'evt_opaque_OTHER' }]);
  const wrongIdResponse = await queryTraceEvent({
    origin: FAKE_ORIGIN,
    readKey: FAKE_READ_KEY,
    requestId,
    transport: wrongEventId,
  });
  assert.deepEqual(verifyQueryResponse(wrongIdResponse, expected), {
    verified: false,
    reason: 'no_matching_event',
  });

  const wrongRequestId = makeTransport([
    { ...baseEvent, attrs: { ...baseEvent.attrs, request_id: 'req-other' } },
  ]);
  const wrongRequestResponse = await queryTraceEvent({
    origin: FAKE_ORIGIN,
    readKey: FAKE_READ_KEY,
    requestId,
    transport: wrongRequestId,
  });
  assert.equal(verifyQueryResponse(wrongRequestResponse, expected).verified, false);

  const wrongPayload = makeTransport([
    {
      ...baseEvent,
      payloads: {
        trace: { ...baseEvent.payloads.trace, response: 'tampered response' },
      },
    },
  ]);
  const wrongPayloadResponse = await queryTraceEvent({
    origin: FAKE_ORIGIN,
    readKey: FAKE_READ_KEY,
    requestId,
    transport: wrongPayload,
  });
  assert.equal(verifyQueryResponse(wrongPayloadResponse, expected).verified, false);

  const missingPayload = makeTransport([{ ...baseEvent, payloads: {} }]);
  const missingPayloadResponse = await queryTraceEvent({
    origin: FAKE_ORIGIN,
    readKey: FAKE_READ_KEY,
    requestId,
    transport: missingPayload,
  });
  assert.equal(verifyQueryResponse(missingPayloadResponse, expected).verified, false);

  const notFound = createFakeTransport(() => ({ status: 404, headers: {}, body: '' }));
  const notFoundResponse = await queryTraceEvent({
    origin: FAKE_ORIGIN,
    readKey: FAKE_READ_KEY,
    requestId,
    transport: notFound,
  });
  assert.deepEqual(verifyQueryResponse(notFoundResponse, expected), {
    verified: false,
    reason: 'not_found',
  });
});

check('isolated synthetic server call uses the helper offline', async () => {
  const fake = createFakeTransport(() => okReceipt(1, 'evt_synthetic'));
  const { tracer, requestId, result } = await runSyntheticServerCall({
    env: syntheticConfig(),
    transport: fake,
    requestId: 'req_synthetic_fixed',
    tracerOptions: { flushIntervalMs: 60000 },
  });
  assert.equal(result, DEMO_RESPONSE);
  assert.equal(requestId, 'req_synthetic_fixed');
  assert.equal(fake.requests.length, 0);
  const receipt = await tracer.flush();
  assert.equal(receipt.accepted, 1);
  const [event] = ndjsonLines(fake.requests[0].body);
  assert.equal(event.attrs.request_id, 'req_synthetic_fixed');
  assert.equal(event.attrs.operation, 'synthetic_model_call');
  assert.equal(event.attrs.status, 'ok');
  assert.equal(event.payloads.trace.prompt, undefined);
  assert.equal(event.payloads.trace.response, undefined);
  assert.ok(event.payloads.trace.steps.length >= 1);
  await tracer.close();
});

async function runOffline() {
  let passed = 0;
  let failed = 0;
  for (const item of offlineChecks) {
    try {
      await item.fn();
      passed++;
      console.log(`PASS ${item.name}`);
    } catch (error) {
      failed++;
      console.error(`FAIL ${item.name}`);
      const text = error && error.stack ? error.stack : String(error);
      console.error(text.split('\n').slice(0, 10).join('\n'));
    }
  }
  console.log(`offline checks: ${passed} passed, ${failed} failed`);
  if (failed > 0) process.exitCode = 1;
}

function wait(ms) {
  return new Promise((resolve) => setTimeout(resolve, ms));
}

async function runLive() {
  const origin = validateLogmothOrigin(process.env.LOGMOTH_INSTANCE_URL);
  const ingestKey = typeof process.env.LOGMOTH_INGEST_KEY === 'string'
    ? process.env.LOGMOTH_INGEST_KEY.trim()
    : '';
  const readKey = typeof process.env.LOGMOTH_READ_KEY === 'string'
    ? process.env.LOGMOTH_READ_KEY.trim()
    : '';

  if (!origin || !ingestKey) {
    console.error('Live mode needs LOGMOTH_INSTANCE_URL (https://<instance>.logmoth.sh) and LOGMOTH_INGEST_KEY in the server environment.');
    process.exitCode = 1;
    return;
  }

  const requestId = randomUUID();
  const { tracer } = await runSyntheticServerCall({
    env: { LOGMOTH_INSTANCE_URL: origin, LOGMOTH_INGEST_KEY: ingestKey },
    requestId,
    includeContent: true,
    safeContent: { prompt: DEMO_PROMPT, response: DEMO_RESPONSE },
  });
  if (!tracer.enabled) {
    console.error(`Tracing is disabled (${tracer.disabledReason}).`);
    process.exitCode = 1;
    return;
  }

  const receipt = await tracer.close();
  console.log(`request_id: ${requestId}`);
  if (receipt.accepted !== 1 || receipt.eventIds.length !== 1) {
    const stats = tracer.getStats();
    console.error(`write: not accepted (accepted=${receipt.accepted}, failed_batches=${receipt.failedBatches}, last_error=${stats.lastError || 'none'})`);
    process.exitCode = 1;
    return;
  }
  const eventId = receipt.eventIds[0];
  console.log(`write: accepted (request_id=${requestId}, event_id=${eventId})`);

  if (!readKey) {
    console.log('read: write-only (LOGMOTH_READ_KEY not set)');
    console.log(`SQL: SELECT *, payloads.trace FROM agent_traces WHERE request_id = '${requestId}' LIMIT 5`);
    return;
  }

  if (readKey === ingestKey) {
    console.error('read: skipped (LOGMOTH_READ_KEY must be a separate read key, not the ingest key)');
    console.log(`SQL: SELECT *, payloads.trace FROM agent_traces WHERE request_id = '${requestId}' LIMIT 5`);
    process.exitCode = 1;
    return;
  }

  let outcome = { verified: false, reason: 'not_queried' };
  for (let attempt = 1; attempt <= 3; attempt++) {
    let response;
    try {
      response = await queryTraceEvent({
        origin,
        readKey,
        requestId,
        transport: liveFetchTransport,
      });
    } catch {
      outcome = { verified: false, reason: 'transport_error' };
      break;
    }
    outcome = verifyQueryResponse(response, {
      expectedEventId: eventId,
      requestId,
      expectedPrompt: DEMO_PROMPT,
      expectedResponse: DEMO_RESPONSE,
    });
    if (outcome.verified) break;
    if (outcome.reason !== 'not_found' && outcome.reason !== 'no_matching_event') break;
    if (attempt < 3) await wait(750);
  }

  if (outcome.verified) {
    console.log(`read: verified (request_id=${requestId}, event_id=${outcome.eventId})`);
    return;
  }
  console.error(`read: not verified (${outcome.reason})`);
  console.log(`SQL: SELECT *, payloads.trace FROM agent_traces WHERE request_id = '${requestId}' LIMIT 5`);
  process.exitCode = 1;
}

if (process.argv.slice(2).includes('--live')) {
  await runLive();
} else {
  await runOffline();
}
