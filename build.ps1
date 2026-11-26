#Requires -Version 5.1
<#
.SYNOPSIS
    Compila y ejecuta todos los ejemplos de C del proyecto.

.DESCRIPTION
    Recorre las carpetas preprocesador\ y bits\, compila cada .c con gcc
    (-Wall -Wextra) y guarda la salida de cada programa en salida\.

.PARAMETER CC
    Compilador a usar. Por defecto: gcc.

.PARAMETER Estandar
    Estándar de C. Por defecto: gnu11 (necesario para , ##__VA_ARGS__).

.PARAMETER SoloCompilar
    Compila pero no ejecuta los ejemplos.

.EXAMPLE
    .\build.ps1

.EXAMPLE
    .\build.ps1 -SoloCompilar

.EXAMPLE
    .\build.ps1 -CC clang -Estandar c11
#>
[CmdletBinding()]
param(
    [string]$CC = "gcc",
    [string]$Estandar = "gnu11",
    [switch]$SoloCompilar
)

$ErrorActionPreference = "Stop"

$raiz   = $PSScriptRoot
$build  = Join-Path $raiz "build"
$salida = Join-Path $raiz "salida"

New-Item -ItemType Directory -Force -Path $build, $salida | Out-Null

# Consola en UTF-8 para que los acentos se vean bien.
try { chcp 65001 > $null } catch { }
try { [Console]::OutputEncoding = [System.Text.UTF8Encoding]::new($false) } catch { }

$archivos = Get-ChildItem -Path $raiz -Recurse -Filter *.c |
    Where-Object { $_.FullName -notmatch '\\build\\' } |
    Sort-Object FullName

if ($archivos.Count -eq 0) {
    Write-Host "No se encontraron archivos .c" -ForegroundColor Yellow
    exit 1
}

$fallos = @()
$indice = 0

foreach ($archivo in $archivos) {
    $indice++
    $rel    = $archivo.FullName.Substring($raiz.Length + 1)
    $nombre = ($rel -replace '\\', '_' -replace '\.c$', '')
    $exe    = Join-Path $build "$nombre.exe"

    Write-Host ""
    Write-Host "[$indice/$($archivos.Count)] $rel" -ForegroundColor Cyan

    & $CC "-std=$Estandar" -Wall -Wextra -O2 -I $archivo.DirectoryName `
        $archivo.FullName -o $exe

    if ($LASTEXITCODE -ne 0) {
        Write-Host "  ERROR de compilacion" -ForegroundColor Red
        $fallos += "$rel (compilacion)"
        continue
    }

    if ($SoloCompilar) { continue }

    $texto = & $exe 2>&1 | Out-String
    if ($LASTEXITCODE -ne 0) {
        Write-Host "  ERROR de ejecucion" -ForegroundColor Red
        $fallos += "$rel (ejecucion)"
    }

    $texto | Out-File -FilePath (Join-Path $salida "$nombre.txt") -Encoding utf8
    Write-Host $texto.TrimEnd()
}

Write-Host ""
if ($fallos.Count -eq 0) {
    Write-Host "OK: $($archivos.Count) ejemplos compilados y ejecutados sin errores." -ForegroundColor Green
    Write-Host "Binarios: $build"
    Write-Host "Salidas:  $salida"
    exit 0
}
else {
    Write-Host "FALLOS:" -ForegroundColor Red
    $fallos | ForEach-Object { Write-Host "  - $_" -ForegroundColor Red }
    exit 1
}
