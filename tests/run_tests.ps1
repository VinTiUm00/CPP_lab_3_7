param(
    [Parameter(Mandatory=$true)]
    [string]$Exe,

    [Parameter(Mandatory=$true)]
    [string]$TestDir
)

$ErrorActionPreference = "Stop"

if (-not (Test-Path $Exe)) { Write-Error "Executable not found: $Exe" }
if (-not (Test-Path $TestDir)) { Write-Error "Test directory not found: $TestDir" }

$Exe = (Resolve-Path $Exe).Path
$TestDir = (Resolve-Path $TestDir).Path

function Quote-Arg($a) {
    if ($a -match '\s') { return "`"$a`"" }
    return $a
}

function Run-Case {
    param(
        [string]$Name,
        [string[]]$ArgList
    )

    Write-Host ""
    Write-Host "========================================"
    Write-Host "TEST: $Name"
    Write-Host "========================================"

    $argLine = ($ArgList | ForEach-Object { Quote-Arg $_ }) -join ' '
    Write-Host "Command: $Exe $argLine"
    Write-Host ""

    & $Exe @ArgList
    Write-Host ""
}

$dir1 = Join-Path $TestDir "dir1"
$dir2 = Join-Path $TestDir "dir2"
$excluded = Join-Path $TestDir "excluded"

Run-Case "1. Base (crc32)" @(
    "-d", $TestDir,
    "-l", "2", "-m", "2", "-s", "5", "--hash", "crc32"
)

Run-Case "2. Exclude directory" @(
    "-d", $TestDir, "-e", $excluded,
    "-l", "3", "-m", "2", "-s", "5", "--hash", "crc32"
)

Run-Case "3. Depth 0 (only dir1, no subdirs)" @(
    "-d", $dir1,
    "-l", "0", "-m", "2", "-s", "5", "--hash", "crc32"
)

Run-Case "4. Depth 1 (dir1 + dir1/sub)" @(
    "-d", $dir1,
    "-l", "1", "-m", "2", "-s", "5", "--hash", "crc32"
)

Run-Case "5. Mask *.txt (case-insensitive)" @(
    "-d", $dir1, "-d", $dir2,
    "-l", "2", "-m", "2", "-s", "5", "--hash", "crc32",
    "--mask", "*.txt"
)

Run-Case "6. Min size 20" @(
    "-d", $dir1, "-d", $dir2,
    "-l", "2", "-m", "20", "-s", "5", "--hash", "crc32"
)

Run-Case "7. MD5 algorithm" @(
    "-d", $dir1, "-d", $dir2,
    "-l", "2", "-m", "2", "-s", "5", "--hash", "md5"
)

Write-Host "All test cases finished."