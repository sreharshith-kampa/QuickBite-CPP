$ErrorActionPreference = 'Stop'
$root = $PSScriptRoot
$layout = Join-Path $root 'build/layout'
$source = Join-Path $layout 'src'
$headers = Join-Path $layout 'include'
New-Item -ItemType Directory -Force -Path $source, $headers | Out-Null
foreach ($name in @('Customer.cpp', 'Database.cpp', 'FoodDeliveryApp.cpp', 'Order.cpp', 'main.cpp')) {
    Copy-Item -LiteralPath (Join-Path $root $name) -Destination $source
}
foreach ($name in @('Customer.h', 'Database.h', 'FoodDeliveryApp.h', 'Order.h', 'Payment.h', 'Restaurant.h', 'User.h')) {
    Copy-Item -LiteralPath (Join-Path $root $name) -Destination $headers
}
& g++ -std=c++17 -Wall -Wextra -pedantic (Join-Path $source 'Customer.cpp') (Join-Path $source 'Database.cpp') (Join-Path $source 'FoodDeliveryApp.cpp') (Join-Path $source 'Order.cpp') (Join-Path $source 'main.cpp') -o (Join-Path $root 'build/food_delivery.exe') -lsqlite3
if ($LASTEXITCODE -ne 0) { throw 'Build failed. Check the C++17 compiler and SQLite development library.' }
