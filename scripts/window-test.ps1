#requires -Version 7.0
param([string]$Build='x64-Release')
$ErrorActionPreference='Stop'
Add-Type -Path "$PSScriptRoot/Window.cs"
$root=Split-Path $PSScriptRoot -Parent
$dir=Join-Path $root ('.tmp/smoke-'+[guid]::NewGuid().ToString('N'))
New-Item -ItemType Directory -Path $dir | Out-Null
Copy-Item -LiteralPath "$root/.build/$Build/NocturneRail.exe" -Destination $dir
if(Test-Path "$root/assets/night.pcm"){Copy-Item -LiteralPath "$root/assets/night.pcm" -Destination $dir}
$p=Start-Process -FilePath "$dir/NocturneRail.exe" -ArgumentList '--portable' -WorkingDirectory $dir -WindowStyle Hidden -PassThru
$w=[IntPtr]::Zero
try {
    for($i=0;$i -lt 60;$i++){
        $w=[RailWindow]::FindWindowEx(0,$w,'NocturneRail','无灯线   /   Nocturne Rail')
        if($w){
            $owner=[uint32]0
            [void][RailWindow]::GetWindowThreadProcessId($w,[ref]$owner)
            if($owner -eq $p.Id){break}
        }
        Start-Sleep -Milliseconds 60
    }
    if(!$w -or $owner -ne $p.Id){throw 'Window not found'}
    if(!$p.WaitForInputIdle(10000)){throw "Startup timed out"}
    Start-Sleep -Milliseconds 900
    foreach ($key in @(13,13,40,40,13,13,77,13)){
        [void][RailWindow]::PostMessage($w,256,$key,1)
        Start-Sleep -Milliseconds 45
        [void][RailWindow]::PostMessage($w,257,$key,1)
        Start-Sleep -Milliseconds 220
    }
    if(!(Test-Path "$dir/saves/line1.sav")){throw 'No checkpoint'}
    $p.Refresh()
    Write-Host "Checkpoint accepted by Win32 window. Working set $($p.WorkingSet64) bytes."
    Start-Sleep -Seconds 1
} finally {
    if($w -and $owner -eq $p.Id){[void][RailWindow]::PostMessage($w,16,0,0)}
    if(!$p.WaitForExit(4000)){$p.Kill();Write-Warning 'Close timed out'}
    if($p.ExitCode -and $w){throw "Game crashed: $($p.ExitCode)"}
}
