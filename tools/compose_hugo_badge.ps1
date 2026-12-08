param(
    [string]$PreviewDirectory = (Join-Path $PSScriptRoot '..\assets\images\previews\hugo')
)

$ErrorActionPreference = 'Stop'
Add-Type -AssemblyName System.Drawing

# The same source crop is applied to every frame. This keeps the badge mark
# pixel-identical instead of asking an image model to redraw it four times.
$logoPath = Join-Path $PreviewDirectory 'openelab-symbol-reference.png'
$logo = [System.Drawing.Bitmap]::new($logoPath)
$logoCrop = [System.Drawing.Rectangle]::new(236, 124, 819, 969)
$markWidth = 37
$markHeight = 44
# Centers are measured from each original badge's white face, rather than
# assuming every animation has the badge at the same canvas coordinates.
$frames = @(
    @{ Name = 'idle';  Cover = @(991, 590, 45, 55); BadgeCenter = @(1015, 614) },
    @{ Name = 'happy'; Cover = @(985, 581, 48, 59); BadgeCenter = @(1006, 605) },
    @{ Name = 'call';  Cover = @(990, 581, 45, 60); BadgeCenter = @(1012, 604) },
    @{ Name = 'dizzy'; Cover = @(973, 556, 47, 63); BadgeCenter = @(995, 579) }
)

try {
    $badgeMark = [System.Drawing.Bitmap]::new($markWidth, $markHeight)
    try {
        $markGraphics = [System.Drawing.Graphics]::FromImage($badgeMark)
        try {
            $markGraphics.InterpolationMode = [System.Drawing.Drawing2D.InterpolationMode]::HighQualityBicubic
            $markGraphics.FillRectangle([System.Drawing.Brushes]::White, 0, 0, $markWidth, $markHeight)
            $markGraphics.DrawImage(
                $logo,
                [System.Drawing.Rectangle]::new(0, 0, $markWidth, $markHeight),
                $logoCrop,
                [System.Drawing.GraphicsUnit]::Pixel)
        } finally {
            $markGraphics.Dispose()
        }
        $badgeMark.Save((Join-Path $PreviewDirectory 'openelab-badge-mark.png'),
                        [System.Drawing.Imaging.ImageFormat]::Png)

    foreach ($frame in $frames) {
        $inputPath = Join-Path $PreviewDirectory ($frame.Name + '.png')
        $outputPath = Join-Path $PreviewDirectory ($frame.Name + '-openelab.png')
        $sprite = [System.Drawing.Bitmap]::new($inputPath)
        try {
            $graphics = [System.Drawing.Graphics]::FromImage($sprite)
            try {
                $graphics.CompositingMode = [System.Drawing.Drawing2D.CompositingMode]::SourceOver
                $graphics.SmoothingMode = [System.Drawing.Drawing2D.SmoothingMode]::None
                $cover = [System.Drawing.Rectangle]::new(
                    $frame.Cover[0], $frame.Cover[1], $frame.Cover[2], $frame.Cover[3])
                $markX = [int][math]::Floor($frame.BadgeCenter[0] - $markWidth / 2)
                $markY = [int][math]::Floor($frame.BadgeCenter[1] - $markHeight / 2)
                $graphics.FillRectangle([System.Drawing.Brushes]::White, $cover)
                $graphics.CompositingMode = [System.Drawing.Drawing2D.CompositingMode]::SourceCopy
                $graphics.DrawImageUnscaled($badgeMark, $markX, $markY)
            } finally {
                $graphics.Dispose()
            }
            $sprite.Save($outputPath, [System.Drawing.Imaging.ImageFormat]::Png)
        } finally {
            $sprite.Dispose()
        }
    }
    } finally {
        $badgeMark.Dispose()
    }
} finally {
    $logo.Dispose()
}
