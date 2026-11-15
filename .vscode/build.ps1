param([string]$File, [string]$Root, [switch]$Run)

# bin is always created in the same folder as the .cpp file
$dir = Split-Path $File
$bin = Join-Path $dir 'bin'
New-Item -ItemType Directory -Path $bin -Force | Out-Null

$name = [IO.Path]::GetFileNameWithoutExtension($File)
$out  = Join-Path $bin "$name.exe"

# programs that use gnuplot-iostream need the Boost iostreams library
$libs = @()
if (Select-String -Path $File -Pattern 'gnuplot-iostream.h' -SimpleMatch -Quiet) {
    $libs += '-lboost_iostreams-mt'
}

& "C:\msys64\ucrt64\bin\g++.exe" -fdiagnostics-color=always -g $File -o $out @libs
if ($LASTEXITCODE -eq 0) {
    Write-Host "Success -> $out"
    if ($Run) {
        # run from the .cpp folder so output files (e.g. grafik.png) land next to the source
        Push-Location $dir
        & $out
        Pop-Location
    }
}
exit $LASTEXITCODE