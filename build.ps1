param([switch]$Test)
$ErrorActionPreference = "Stop"
Push-Location $PSScriptRoot
try {
    New-Item -ItemType Directory -Force -Path build | Out-Null
    & g++ -std=c++17 -Wall -Wextra -Wpedantic -Iinclude src/quickbite.cpp src/main.cpp -o build/quickbite.exe
    if ($LASTEXITCODE -ne 0) { throw "Application build failed." }
    if ($Test) {
        & g++ -std=c++17 -Wall -Wextra -Wpedantic -Iinclude src/quickbite.cpp tests/test.cpp -o build/quickbite_test.exe
        if ($LASTEXITCODE -ne 0) { throw "Test build failed." }
        & ./build/quickbite_test.exe
        if ($LASTEXITCODE -ne 0) { throw "Tests failed." }
    }
} finally {
    Pop-Location
}
