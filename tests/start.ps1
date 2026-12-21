# Starts the program on Windows while a window with a very long title is in front.
param([Parameter(Mandatory)][string]$Exe)
$ErrorActionPreference = "Stop"
Add-Type -AssemblyName System.Windows.Forms, System.Drawing
$form = [Windows.Forms.Form]@{ Text = "x" * 5000; TopMost = $true; Width = 300; Height = 120; StartPosition = "Manual" }
$form.Show()
$app = Start-Process (Resolve-Path $Exe) -WorkingDirectory $env:TEMP -PassThru
foreach ($i in 1..60) {
    if ($i % 10 -eq 0) { $form.Activate() }
    [Windows.Forms.Application]::DoEvents()
    Start-Sleep -Milliseconds 150
}
$area = [Windows.Forms.SystemInformation]::VirtualScreen
$image = [Drawing.Bitmap]::new($area.Width, $area.Height)
[Drawing.Graphics]::FromImage($image).CopyFromScreen($area.Location, [Drawing.Point]::Empty, $area.Size)
$image.Save((Join-Path (Get-Location) "windows.png"))
if ($app.HasExited) { throw "FAIL the program ended with code $($app.ExitCode)" }
$app.Refresh()
if ($app.MainWindowTitle -ne "Bongo Cat for osu!") { throw "FAIL the window is: $($app.MainWindowTitle)" }
"ok   it runs, and a long title does no harm"
Stop-Process $app -Force
