# run_demo.ps1 - feeds demo_inputs.txt into Linkup to show every feature.
# It runs on fresh demo data in a temporary folder, so your own data folder is not touched.
$root = Split-Path $PSScriptRoot -Parent
Set-Location $root

$tmp = Join-Path $env:TEMP "linkup-demo-data"
Remove-Item $tmp -Recurse -Force -ErrorAction SilentlyContinue   # empty folder => app builds fresh demo data

# The feed "jump" step uses a date 6 days ago, so the demo works on any day.
$jumpDate = (Get-Date).AddDays(-6).ToString("yyyy-MM-dd")
$inputs = (Get-Content "$PSScriptRoot\demo_inputs.txt") -replace '\{\{JUMP_DATE\}\}', $jumpDate

$OutputEncoding = New-Object System.Text.UTF8Encoding $false     # no byte-order mark
$inputs | & "$root\linkup.exe" $tmp

Write-Host ""
Write-Host "=== Demo finished. Scroll up to see every feature. Your data folder was not changed. ==="
