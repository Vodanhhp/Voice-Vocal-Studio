param(
    [string]$ExePath = ""
)

$ErrorActionPreference = "Stop"
$repoRoot = Split-Path -Parent $PSScriptRoot
$payload = Join-Path $PSScriptRoot "Payload"
$target = Join-Path $payload "VoiceVocalStudio.exe"

if ([string]::IsNullOrWhiteSpace($ExePath)) {
    $candidates = @(
        (Join-Path $repoRoot "Builds\\VisualStudio2026\\x64\\Release\\VoiceVocalStudio.exe"),
        (Join-Path $repoRoot "Builds\\VisualStudio2026\\x64\\Release\\App\\VoiceVocalStudio.exe")
    )
    $ExePath = $candidates | Where-Object { Test-Path $_ } | Select-Object -First 1
}

if ([string]::IsNullOrWhiteSpace($ExePath) -or -not (Test-Path $ExePath)) {
    throw "Khong tim thay VoiceVocalStudio.exe ban Release. Hay build Release trong Visual Studio, sau do chay: .\\PreparePayload.ps1 -ExePath 'duong-dan-den-exe'"
}

New-Item -ItemType Directory -Force -Path $payload | Out-Null
Copy-Item -LiteralPath $ExePath -Destination $target -Force

$guide = Join-Path $repoRoot "HUONG_DAN_SU_DUNG.txt"
if (-not (Test-Path $guide)) {
    throw "Khong tim thay HUONG_DAN_SU_DUNG.txt tai thu muc goc repository."
}

Write-Host "Da chuan bi payload:"
Write-Host "  Ung dung: $target"
Write-Host "  Huong dan: $guide"
Write-Host ""
Write-Host "Mo Installer\\VoiceVocalStudio.iss bang Inno Setup Compiler va bam Compile."
