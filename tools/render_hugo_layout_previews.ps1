param(
    [string]$OutputDirectory = (Join-Path $PSScriptRoot '..\assets\images\previews\hugo\layouts')
)

$ErrorActionPreference = 'Stop'
Add-Type -AssemblyName System.Drawing

New-Item -ItemType Directory -Path $OutputDirectory -Force | Out-Null
$hugoPath = Join-Path $PSScriptRoot '..\assets\images\previews\hugo\idle-openelab.png'
$hugo = [System.Drawing.Bitmap]::new($hugoPath)
$source = [System.Drawing.Rectangle]::new(508, 187, 682, 517)

function Paint-Rect($g, $hex, $x, $y, $w, $h) {
    $brush = [System.Drawing.SolidBrush]::new([System.Drawing.ColorTranslator]::FromHtml($hex))
    try { $g.FillRectangle($brush, $x, $y, $w, $h) } finally { $brush.Dispose() }
}

function Paint-Panel($g, $x, $y, $w, $h, $border = $null) {
    Paint-Rect $g '#25354a' $x $y $w $h
    if ($border) {
        $pen = [System.Drawing.Pen]::new([System.Drawing.ColorTranslator]::FromHtml($border), 1)
        try { $g.DrawRectangle($pen, $x, $y, ($w - 1), ($h - 1)) } finally { $pen.Dispose() }
    }
}

function Paint-Text($g, $value, $x, $y, $w, $h, $size, $hex, $center = $false) {
    $font = [System.Drawing.Font]::new('Arial', [float]$size,
        [System.Drawing.FontStyle]::Bold, [System.Drawing.GraphicsUnit]::Pixel)
    $brush = [System.Drawing.SolidBrush]::new([System.Drawing.ColorTranslator]::FromHtml($hex))
    $format = [System.Drawing.StringFormat]::new()
    $format.FormatFlags = [System.Drawing.StringFormatFlags]::NoWrap
    if ($center) { $format.Alignment = [System.Drawing.StringAlignment]::Center }
    try {
        $g.DrawString($value, $font, $brush,
            [System.Drawing.RectangleF]::new($x, $y, $w, $h), $format)
    } finally {
        $format.Dispose(); $brush.Dispose(); $font.Dispose()
    }
}

function Paint-Bar($g, $x, $y, $w, $value, $hex) {
    Paint-Rect $g '#30475b' $x $y $w 5
    Paint-Rect $g $hex $x $y ([int][math]::Round($w * $value / 100)) 5
}

function Paint-Footer($g) {
    Paint-Rect $g '#283f50' 0 145 320 25
    $labels = @('F FEED', 'P PLAY', 'S SLEEP', 'M PETS', 'H HELP')
    $edges = @(0, 62, 124, 196, 258, 320)
    for ($i = 0; $i -lt 5; $i++) {
        Paint-Text $g $labels[$i] $edges[$i] 152 ($edges[$i + 1] - $edges[$i]) 14 9 '#f2efe5' $true
    }
}

function Paint-Header($g, $title, $height = 24) {
    Paint-Rect $g '#203447' 0 0 320 $height
    Paint-Text $g $title 12 4 205 16 12 '#f2efe5'
    Paint-Text $g 'SOUND ON' 224 5 85 14 10 '#91c9bb' $true
}

function Paint-Hugo($g, $x, $y, $w, $h) {
    $g.DrawImage($hugo, [System.Drawing.Rectangle]::new($x, $y, $w, $h),
        $source, [System.Drawing.GraphicsUnit]::Pixel)
}

function Save-Layout($name, $paint) {
    $canvas = [System.Drawing.Bitmap]::new(320, 170)
    $g = [System.Drawing.Graphics]::FromImage($canvas)
    try {
        $g.Clear([System.Drawing.ColorTranslator]::FromHtml('#172637'))
        $g.InterpolationMode = [System.Drawing.Drawing2D.InterpolationMode]::HighQualityBicubic
        $g.CompositingQuality = [System.Drawing.Drawing2D.CompositingQuality]::HighQuality
        $g.TextRenderingHint = [System.Drawing.Text.TextRenderingHint]::AntiAliasGridFit
        & $paint $g
        $canvas.Save((Join-Path $OutputDirectory ($name + '.png')),
                     [System.Drawing.Imaging.ImageFormat]::Png)
    } finally {
        $g.Dispose(); $canvas.Dispose()
    }
}

try {
    Save-Layout '01-current-three-column' {
        param($g)
        Paint-Header $g 'CARDPET ZERO'
        Paint-Panel $g 10 28 74 112
        Paint-Text $g 'PET' 19 37 54 12 9 '#a6b4c2'
        Paint-Text $g 'HUGO' 19 56 60 22 18 '#d99b5c'
        Paint-Text $g 'HAPPY' 19 85 58 14 11 '#d99b5c'
        Paint-Text $g 'YOUR' 19 111 58 12 9 '#a6b4c2'
        Paint-Text $g 'FRIEND' 19 125 58 12 9 '#a6b4c2'
        Paint-Panel $g 92 27 120 113 '#d99b5c'
        Paint-Hugo $g 99 34 106 80
        Paint-Text $g 'IDLE' 92 121 120 14 10 '#a6b4c2' $true
        Paint-Panel $g 220 28 90 112
        Paint-Text $g 'FULL' 227 38 75 12 10 '#a6b4c2'
        Paint-Bar $g 227 53 76 72 '#f2b96d'
        Paint-Text $g 'ENERGY' 227 70 75 12 10 '#a6b4c2'
        Paint-Bar $g 227 85 76 76 '#91c9bb'
        Paint-Text $g 'MOOD' 227 102 75 12 10 '#a6b4c2'
        Paint-Bar $g 227 117 76 75 '#d4a9d8'
        Paint-Footer $g
    }

    Save-Layout '02-hugo-wide-stage' {
        param($g)
        Paint-Header $g 'CARDPET ZERO / HUGO'
        Paint-Panel $g 8 27 184 114 '#d99b5c'
        Paint-Hugo $g 27 29 148 112
        Paint-Panel $g 199 27 112 114
        Paint-Text $g 'HUGO' 207 31 94 20 16 '#d99b5c'
        Paint-Text $g 'HAPPY' 207 50 94 12 10 '#f2efe5'
        Paint-Text $g 'FULL' 207 66 94 10 9 '#a6b4c2'
        Paint-Bar $g 207 78 95 72 '#f2b96d'
        Paint-Text $g 'ENERGY' 207 86 94 10 9 '#a6b4c2'
        Paint-Bar $g 207 98 95 76 '#91c9bb'
        Paint-Text $g 'MOOD' 207 106 94 10 9 '#a6b4c2'
        Paint-Bar $g 207 118 95 75 '#d4a9d8'
        Paint-Text $g 'IDLE' 207 128 94 11 9 '#d99b5c'
        Paint-Footer $g
    }

    Save-Layout '03-hugo-spotlight' {
        param($g)
        Paint-Header $g 'HUGO / IDLE' 19
        Paint-Panel $g 5 20 192 122 '#425568'
        Paint-Hugo $g 18 20 160 121
        Paint-Panel $g 204 20 110 122
        Paint-Text $g 'HUGO' 212 26 93 20 16 '#d99b5c'
        Paint-Text $g 'HAPPY' 212 47 93 13 10 '#f2efe5'
        Paint-Text $g 'FULL' 212 65 93 10 9 '#a6b4c2'
        Paint-Bar $g 212 77 94 72 '#f2b96d'
        Paint-Text $g 'ENERGY' 212 88 93 10 9 '#a6b4c2'
        Paint-Bar $g 212 100 94 76 '#91c9bb'
        Paint-Text $g 'MOOD' 212 111 93 10 9 '#a6b4c2'
        Paint-Bar $g 212 123 94 75 '#d4a9d8'
        Paint-Footer $g
    }
} finally {
    $hugo.Dispose()
}
