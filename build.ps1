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

$flags = @("-std=c++17", "-O2", "-static", "-Wall", "-Wextra", "-Iinclude")

Write-Host "[1/5] Bien dich chuong trinh chinh -> build/tkb_app.exe" -ForegroundColor Cyan
& g++ @flags @appSources -o build/tkb_app.exe
if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }

Write-Host "[2/5] Bien dich test_loader_validator -> build/test_loader_validator.exe" -ForegroundColor Cyan
& g++ @flags @commonSources tests/test_loader_validator.cpp -o build/test_loader_validator.exe
if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }

Write-Host "[3/5] Bien dich test_greedy -> build/test_greedy.exe" -ForegroundColor Cyan
& g++ @flags @commonSources src/greedy_scheduler.cpp tests/test_greedy.cpp -o build/test_greedy.exe
if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }

Write-Host "[4/5] Bien dich test_backtracking -> build/test_backtracking.exe" -ForegroundColor Cyan
& g++ @flags @commonSources src/backtracking_scheduler.cpp tests/test_backtracking.cpp -o build/test_backtracking.exe
if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }

Write-Host "[5/5] Bien dich test_improved -> build/test_improved.exe" -ForegroundColor Cyan
& g++ @flags @commonSources src/improved_scheduler.cpp tests/test_improved.cpp -o build/test_improved.exe
if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }

Write-Host "Bien dich thanh cong toan bo chuong trinh va 4 bo kiem thu!" -ForegroundColor Green

if ($RunTests) {
    $tests = @(
        "build/test_loader_validator.exe",
        "build/test_greedy.exe",
        "build/test_backtracking.exe",
        "build/test_improved.exe"
    )
    foreach ($t in $tests) {
        Write-Host "`n>>> Chay $t" -ForegroundColor Yellow
        & .\$t
        if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    }
    Write-Host "`nTAT CA 4 BO KIEM THU DEU PASS!" -ForegroundColor Green
}
