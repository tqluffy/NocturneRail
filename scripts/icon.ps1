# A small enamel signal badge in a 32-bit ICO / DIB.
$path=Join-Path $PSScriptRoot '../assets/night.ico'
$f=[IO.BinaryWriter]::new([IO.File]::Create($path))
try{
    foreach($n in 0,1,1){$f.Write([uint16]$n)}
    $f.Write([byte[]]@(32,32,0,0))
    $f.Write([uint16]1)
    $f.Write([uint16]32)
    foreach($n in 4264,22,40,32,64){$f.Write([int]$n)}
    $f.Write([uint16]1)
    $f.Write([uint16]32)
    foreach($n in 0,4096,0,0,0,0){$f.Write([int]$n)}
    for($y=31;$y -ge 0;--$y){
        for($x=0;$x -lt 32;++$x){
            $dx=[math]::Abs($x-15.5)
            $r=[math]::Sqrt($dx*$dx+($y-15.5)*($y-15.5))
            $v=if($r -gt 15.5){0}elseif($r -gt 14){0xffeeb45c}elseif($r -gt 13){0xff702e27}
            elseif($dx*$dx+($y-10)*($y-10) -lt 23){0xff1b192f}
            elseif($dx*$dx+($y-11)*($y-11) -lt 30){0xffffcf73}
            elseif($y -ge 17 -and $y -le 24 -and [math]::Abs($dx-($y-15)*0.9) -lt 1.2){0xffe09842}
            elseif(($y -eq 20 -or $y -eq 23) -and $dx -lt ($y-13)){0xffd58338}
            elseif($y -eq 16 -and $dx -lt 11){0xffffdb81}
            else{0xff111d32}
            $f.Write([int]$v)
        }
    }
    $f.Write([byte[]]::new(128))
}finally{$f.Dispose()}
