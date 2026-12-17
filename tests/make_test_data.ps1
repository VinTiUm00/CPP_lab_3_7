param(
    [string]$OutDir = (Join-Path $PSScriptRoot "test_data")
)

$ErrorActionPreference = "Stop"

if (Test-Path $OutDir) { Remove-Item -Recurse -Force $OutDir }

$dirs = @("dir1", "dir2", "dir1\sub", "excluded")
foreach ($d in $dirs) {
    New-Item -ItemType Directory -Force -Path (Join-Path $OutDir $d) | Out-Null
}

function Write-Bytes($path, [byte[]]$bytes) {
    [System.IO.File]::WriteAllBytes($path, $bytes)
}

function Write-Ascii($path, $text) {
    [System.IO.File]::WriteAllBytes($path, [System.Text.Encoding]::ASCII.GetBytes($text))
}

# Группа 1: world.txt и копия
Write-Ascii (Join-Path $OutDir "dir1\world.txt") "Hello, World`n"
Write-Ascii (Join-Path $OutDir "dir2\world_copy.txt") "Hello, World`n"

# Группа 2: три одинаковых файла
Write-Ascii (Join-Path $OutDir "dir1\cpp.txt") "Hello, C++`n"
Write-Ascii (Join-Path $OutDir "dir2\cpp_copy1.txt") "Hello, C++`n"
Write-Ascii (Join-Path $OutDir "dir1\sub\cpp_copy2.txt") "Hello, C++`n"

# Группа 3: одинаковый первый блок, разный второй
Write-Ascii (Join-Path $OutDir "dir1\same_prefix1.bin") "HelloAAAAA"
Write-Ascii (Join-Path $OutDir "dir2\same_prefix2.bin") "HelloBBBBB"

# Уникальный файл (не должен читаться)
Write-Ascii (Join-Path $OutDir "dir1\unique.bin") "unique content here 1234567890"

# Исключённая директория
Write-Ascii (Join-Path $OutDir "excluded\world_excluded.txt") "Hello, World`n"

# Маска в верхнем регистре
Write-Ascii (Join-Path $OutDir "dir2\WORLD_UPPER.TXT") "Hello, World`n"

# Файл меньше min_size
Write-Ascii (Join-Path $OutDir "dir1\tiny.txt") "x"

# Пустой файл
Write-Bytes (Join-Path $OutDir "dir1\empty.txt") @()

# Файл с лишним нулевым байтом (другой размер)
$worldBytes = [System.Text.Encoding]::ASCII.GetBytes("Hello, World`n")
Write-Bytes (Join-Path $OutDir "dir2\world_extra_zero.bin") ($worldBytes + [byte]0)

Write-Host "Test data created in $OutDir"