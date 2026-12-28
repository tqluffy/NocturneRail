#requires -Version 7.0
param([string]$Build='x64-Release')
$ErrorActionPreference='Stop'
$root=Split-Path $PSScriptRoot -Parent
$out=Join-Path $root '.output'
$dir=Join-Path $out 'NocturneRail'
New-Item -ItemType Directory -Path $dir -Force | Out-Null
$manifest='NocturneRail.exe','night.pcm','PLAY-zh-CN.txt','PLAY-en.txt'
foreach($name in $manifest){
    $source=if($name.EndsWith('.txt')){"$root/docs/$name"}else{"$root/.build/$Build/$name"}
    Copy-Item -LiteralPath $source -Destination "$dir/$name" -Force
}
$checks=foreach($name in $manifest){
    $h=Get-FileHash -LiteralPath "$dir/$name" -Algorithm SHA256
    $h.Hash.ToLowerInvariant()+'  '+$name
}
$checks | Set-Content -Encoding ascii "$dir/SHA256SUMS.txt"
$zip=Join-Path $out 'NocturneRail-v0.1.0-win64.zip'
$members=($manifest+'SHA256SUMS.txt') | ForEach-Object {Join-Path $dir $_}
Compress-Archive -LiteralPath $members -DestinationPath $zip -Force
$test=Join-Path $root ('.tmp/verify-'+[guid]::NewGuid().ToString('N'))
Expand-Archive -LiteralPath $zip -DestinationPath $test
foreach($name in ($manifest+'SHA256SUMS.txt')){
    if((Get-FileHash -LiteralPath "$test/$name").Hash -ne (Get-FileHash -LiteralPath "$dir/$name").Hash){throw "Zip mismatch $name"}
}
Get-FileHash -Algorithm SHA256 -LiteralPath $zip | ForEach-Object { $_.Hash.ToLowerInvariant()+'  '+(Split-Path $_.Path -Leaf) } | Set-Content -Encoding ascii "$out/SHA256SUMS.txt"
Get-Content "$out/SHA256SUMS.txt"
