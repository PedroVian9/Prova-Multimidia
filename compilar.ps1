$ErrorActionPreference = 'Stop'

$compilador = Join-Path $PSScriptRoot '.ferramentas/w64devkit/bin/g++.exe'
$sdk = Join-Path $PSScriptRoot '.ferramentas/gstreamer-sdk'
$fonte = Join-Path $PSScriptRoot 'pipeline.cpp'
$saida = Join-Path $PSScriptRoot 'video.exe'

& $compilador -std=c++17 -O2 -static-libgcc -static-libstdc++ `
    "-I$sdk/include/gstreamer-1.0" "-I$sdk/include/glib-2.0" "-I$sdk/lib/glib-2.0/include" `
    $fonte -o $saida "$sdk/lib/gstreamer-1.0.lib" "$sdk/lib/gobject-2.0.lib" "$sdk/lib/glib-2.0.lib"

if ($LASTEXITCODE -ne 0) { throw 'Falha na compilacao.' }
Write-Host "Compilado em $saida"
