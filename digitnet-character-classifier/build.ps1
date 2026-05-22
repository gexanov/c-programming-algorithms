$ErrorActionPreference = "Stop"

function Try-NativeBuild {
    param(
        [string]$Compiler,
        [string[]]$CompilerArgs
    )
    $cmd = Get-Command $Compiler -ErrorAction SilentlyContinue
    if (-not $cmd) { return $false }
    & $Compiler @CompilerArgs
    return ($LASTEXITCODE -eq 0)
}

$common = @("-O2", "-std=c99", "-Wall", "-Wextra", "src/digitnet.c", "-o", "digitnet.exe")

if (Try-NativeBuild "gcc" $common) {
    Write-Host "Built digitnet.exe with gcc"
    exit 0
}

if (Try-NativeBuild "clang" $common) {
    Write-Host "Built digitnet.exe with clang"
    exit 0
}

if (Get-Command wsl -ErrorAction SilentlyContinue) {
    wsl sh -lc "gcc -O2 -std=c99 -Wall -Wextra -pedantic src/digitnet.c -lm -o digitnet"
    if ($LASTEXITCODE -eq 0) {
        Write-Host "Built Linux executable ./digitnet with WSL gcc"
        exit 0
    }
}

throw "No working C compiler found. Install GCC/MinGW, LLVM/Clang, or use WSL with gcc."
