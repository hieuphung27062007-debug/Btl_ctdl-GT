param(
    [switch]$RunTests
)

$ErrorActionPreference = "Stop"

New-Item -ItemType Directory -Force -Path "build" | Out-Null

$commonSources = @(
    "src/models.cpp",
    "src/data_loader.cpp",
    "src/validator.cpp"
)

$appSources = $commonSources + @(
    "src/greedy_scheduler.cpp",
    "src/display_and_report.cpp",
    "src/backtracking_scheduler.cpp",
    "src/improved_scheduler.cpp",
    "src/benchmark.cpp",
    "src/main.cpp"
)

$testSources = $commonSources + @(
    "tests/test_loader_validator.cpp"
)

Write-Host "[1/2] Bien dich chuong trinh chinh -> build/tkb_app.exe" -ForegroundColor Cyan
& g++ -std=c++17 -O2 -Wall -Wextra -Iinclude @appSources -o build/tkb_app.exe
if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }

Write-Host "[2/2] Bien dich bo kiem thu -> build/test_loader_validator.exe" -ForegroundColor Cyan
& g++ -std=c++17 -O2 -Wall -Wextra -Iinclude @testSources -o build/test_loader_validator.exe
if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }

Write-Host "Bien dich thanh cong!" -ForegroundColor Green

if ($RunTests) {
    Write-Host "`nChay bo kiem thu tu dong..." -ForegroundColor Yellow
    & .\build\test_loader_validator.exe
    exit $LASTEXITCODE
}
