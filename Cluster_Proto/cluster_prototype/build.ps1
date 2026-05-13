printf("Starting...\n"); fflush(stdout);$gcc = "C:\Users\SwarnaBharathAbburi\AppData\Local\Microsoft\WinGet\Packages\BrechtSanders.WinLibs.POSIX.UCRT_Microsoft.Winget.Source_8wekyb3d8bbwe\mingw64"
$GPP = "$gcc\bin\g++.exe"
$targetInc = "$gcc\include\c++\14.2.0\x86_64-w64-mingw32"

Set-Location $PSScriptRoot
if (-not (Test-Path build)) { New-Item -ItemType Directory -Path build | Out-Null }

$sources = @(
    @{ src = "src/can/CANMessage.cpp";              obj = "build/CANMessage.o";          extra = @() },
    @{ src = "src/can/CANBus.cpp";                  obj = "build/CANBus.o";              extra = @() },
    @{ src = "src/vehicle/VehicleData.cpp";          obj = "build/VehicleData.o";         extra = @() },
    @{ src = "src/cluster/Telltales.cpp";            obj = "build/Telltales.o";           extra = @() },
    @{ src = "src/cluster/WarningManager.cpp";       obj = "build/WarningManager.o";      extra = @() },
    @{ src = "src/cluster/InstrumentCluster.cpp";    obj = "build/InstrumentCluster.o";   extra = @("-I", "src") },
    @{ src = "src/main.cpp";                         obj = "build/main.o";                extra = @("-I", "src") }
)

$failed = $false
foreach ($s in $sources) {
    Write-Host "Compiling $($s.src)..."
    $args = @("-std=c++17", "-I", "include", "-isystem", $targetInc, "-g") + $s.extra + @("-c", $s.src, "-o", $s.obj)
    & $GPP @args 2>&1
    if ($LASTEXITCODE -ne 0) { $failed = $true; break }
}

if (-not $failed) {
    Write-Host "Linking..."
    $objs = $sources | ForEach-Object { $_.obj }
    & $GPP @objs -o build/cluster_prototype.exe 2>&1
    if ($LASTEXITCODE -ne 0) { $failed = $true }
}

if ($failed) {
    Write-Host "BUILD FAILED" -ForegroundColor Red
    exit 1
} else {
    Write-Host "BUILD SUCCEEDED -> build/cluster_prototype.exe" -ForegroundColor Green
    exit 0
}
