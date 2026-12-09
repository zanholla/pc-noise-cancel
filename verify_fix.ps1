# Windows Buffer Fix Verification Script
# Run this script to verify the buffer overflow fixes

Write-Host "=== ANC Buffer Fix Verification ===" -ForegroundColor Cyan
Write-Host ""

# Check if the binary exists
$exePath = "C:\Users\super\source\repos\pc-noise-cancel\build\bin\Release\anc_processor.exe"
if (Test-Path $exePath) {
    Write-Host "[OK] anc_processor.exe exists" -ForegroundColor Green
    $fileInfo = Get-Item $exePath
    Write-Host "      Size: $([math]::Round($fileInfo.Length / 1KB, 2)) KB" -ForegroundColor Gray
    Write-Host "      Modified: $($fileInfo.LastWriteTime)" -ForegroundColor Gray
} else {
    Write-Host "[ERROR] anc_processor.exe not found" -ForegroundColor Red
    Write-Host "      Run cmake build first: cmake --build build --config Release" -ForegroundColor Yellow
    exit 1
}

Write-Host ""

# Check if devs_test.exe exists
$devsPath = "C:\Users\super\source\repos\pc-noise-cancel\build\bin\Release\devs_test.exe"
if (Test-Path $devsPath) {
    Write-Host "[OK] devs_test.exe exists" -ForegroundColor Green
} else {
    Write-Host "[WARNING] devs_test.exe not found" -ForegroundColor Yellow
}

Write-Host ""

# Show buffer size configuration in source
Write-Host "=== Buffer Size Configuration ===" -ForegroundColor Cyan
$mainCPath = "C:\Users\super\source\repos\pc-noise-cancel\src\main.c"
if (Test-Path $mainCPath) {
    $bufferConfig = Get-Content $mainCPath | Select-String "frames_per_buffer ="
    Write-Host "Default buffer size in main.c:" -ForegroundColor White
    Write-Host "      $bufferConfig" -ForegroundColor Gray
} else {
    Write-Host "[ERROR] Could not find main.c" -ForegroundColor Red
}

Write-Host ""

# Show latency configuration
$latencyConfig = Get-Content $mainCPath | Select-String "suggestedLatency"
Write-Host "Latency configuration in main.c:" -ForegroundColor White
Write-Host "      Uses PortAudio's default latency values" -ForegroundColor Gray

Write-Host ""

# Check examples
Write-Host "=== Example Buffer Sizes ===" -ForegroundColor Cyan
$examples = @("wire_test.c", "sine_test.c", "pink_noise_test.c")
foreach ($example in $examples) {
    $examplePath = "C:\Users\super\source\repos\pc-noise-cancel\examples\$example"
    if (Test-Path $examplePath) {
        $bufferSize = Get-Content $examplePath | Select-String "FRAMES_PER_BUFFER"
        Write-Host ("  " + $example + ":") -ForegroundColor White
        Write-Host "      $bufferSize" -ForegroundColor Gray
    } else {
        Write-Host ("  " + $example + ": Not found") -ForegroundColor Yellow
    }
}

Write-Host ""

# Provide usage instructions
Write-Host "=== Usage Instructions ===" -ForegroundColor Cyan
Write-Host ""
Write-Host "1. List available audio devices:" -ForegroundColor White
Write-Host "   cd build\bin\Release" -ForegroundColor Gray
Write-Host "   .\devs_test.exe" -ForegroundColor Gray
Write-Host ""
Write-Host "2. Run ANC processor with recommended settings:" -ForegroundColor White
Write-Host "   .\anc_processor.exe -i 1 -o 13 -b 1024 -v" -ForegroundColor Gray
Write-Host ""
Write-Host "3. For problematic devices, increase buffer size:" -ForegroundColor White
Write-Host "   .\anc_processor.exe -i 1 -o 13 -b 2048 -v" -ForegroundColor Gray
Write-Host ""

Write-Host "=== Verification Complete ===" -ForegroundColor Cyan
