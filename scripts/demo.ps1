#requires -Version 7.0
param([string]$Build='x64-Release')
$ErrorActionPreference='Stop'
$root=Split-Path $PSScriptRoot -Parent
$dir=(Resolve-Path "$root/.build/$Build").Path
if(!$dir.StartsWith("$root\.build\",[StringComparison]::OrdinalIgnoreCase)){throw 'Unexpected build directory'}
$preview=Join-Path $root '.output/preview'
New-Item -ItemType Directory -Path $preview -Force | Out-Null
$env:RAIL_VIDEO='yes'
Push-Location $dir
try {
    $p=Start-Process -FilePath "$dir/replay.exe" -WorkingDirectory $dir -WindowStyle Hidden -PassThru -Wait
    if($p.ExitCode){throw "Replay failed $($p.ExitCode)"}
    & ffmpeg -loglevel error -y -f rawvideo -pix_fmt bgr0 -s 640x360 -r 20 -i demo.bgra -f s16le -ar 32000 -ac 2 -i demo.pcm -vf 'scale=1280:720:flags=neighbor' -pix_fmt yuv420p -c:v libx264 -preset veryfast -crf 17 -c:a aac -b:a 160k -movflags +faststart "$preview/NocturneRail.mp4"
    if($LASTEXITCODE){throw 'Encoding failed'}
    & ffmpeg -v error -i "$preview/NocturneRail.mp4" -f null -
    if($LASTEXITCODE){throw 'Video verification failed'}
    foreach($name in 'title','cab','passenger','field1','field3','inspector','menu29','menu5-en','field3-en','menu5','menu11','menu10','menu7','options','pause','bag','hazard','menu20','mine','dive','pump','spool','rescue','blank','profile','profile-en','clinic','talk','fleet','fleet-en','fire','depot','fork','coupler','yard','crane','lift','knock','moth','divebomb','doors','doors-en','locker','assigned','fates','personal','audit','grounded','fort','fort-en','keeper','strike','delay','heart','flare','kite','wen','su','bus','junction','east-fork','broadcast','keys3','menu19','menu19-en','storm','spire','guide','rigger','frequency','frequency-en','distress','top','wheel','announcer','announcer-en','reservoir','reservoir-en','shadows','ninth'){
        & ffmpeg -loglevel error -y -i "$name.bmp" -vf 'scale=1280:720:flags=neighbor' "$preview/$name.png"
        if($LASTEXITCODE){throw 'Capture conversion failed'}
    }
    Remove-Item -LiteralPath "$dir/demo.bgra","$dir/demo.pcm"
} finally {
    Pop-Location
    Remove-Item Env:RAIL_VIDEO -ErrorAction SilentlyContinue
}
