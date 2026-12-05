# windows-build-msi.ps1 — build one Notepatra MSI with WiX v3 (heat + candle +
# light) from an assembled bundle directory. Used by build.yml for the Lite,
# Full and Local AI MSIs; run from anywhere, it works in the repo root.
#
#   pwsh scripts/windows-build-msi.ps1 -BundleDir notepatra-win -Version 0.1.137 `
#        -Out notepatra-0.1.137.msi -ObjDir obj\msi-lite [-NoCloud]
#
# Each call harvests into its own -ObjDir and never edits installers/windows.wxs,
# so the three builds cannot leak into each other. (Before v0.1.137 the Lite
# step rewrote windows.wxs in place and the Full step copied the rewritten file,
# which is why the Full MSI never linked: LGHT0094 on HarvestedComponents.)
#
# installers/windows.wxs authors notepatra.exe itself (MainExecutable: file
# associations, shell verbs, PATH). heat harvests the whole bundle, so
# installers/heat-exclude-main-exe.xsl removes the harvested copy; the check
# below then fails the build if ANY file windows.wxs authors is still harvested
# (ICE30: one file, two components), before light even runs.
#
# On any failure the -Out file is deleted, so a half-linked or ICE-failed MSI
# can never be uploaded. Exit 0 = MSI built and validated by light's ICEs.
# UNEXECUTED when written (authored on Linux); first real run is in CI.
param(
    [Parameter(Mandatory = $true)][string]$BundleDir,
    [Parameter(Mandatory = $true)][string]$Version,
    [Parameter(Mandatory = $true)][string]$Out,
    [Parameter(Mandatory = $true)][string]$ObjDir,
    [switch]$NoCloud
)
$ErrorActionPreference = 'Stop'
Set-Location (Split-Path -Parent $PSScriptRoot)

function Fail([string]$msg) {
    Write-Host "::error::$msg"
    Remove-Item -LiteralPath $Out -Force -ErrorAction SilentlyContinue
    exit 1
}
trap { Fail "windows-build-msi.ps1 ($Out): $_" }

# A stale file from an earlier run must not survive a failed link.
Remove-Item -LiteralPath $Out -Force -ErrorAction SilentlyContinue
if (-not (Test-Path -LiteralPath "$BundleDir\notepatra.exe" -PathType Leaf)) {
    Fail "$BundleDir\notepatra.exe does not exist"
}
if (Test-Path -LiteralPath $ObjDir) { Remove-Item -Recurse -Force -LiteralPath $ObjDir }
New-Item -ItemType Directory -Force -Path $ObjDir | Out-Null

# WiX v3 is on the windows-2025 image (WIX env var); chocolatey is the fallback.
$wixBin = if ($env:WIX) { Join-Path $env:WIX 'bin' } else { '' }
if (-not $wixBin -or -not (Test-Path -LiteralPath (Join-Path $wixBin 'light.exe'))) {
    Write-Host "::warning::WiX not found via the WIX env var, trying the default install paths / chocolatey"
    $wixBin = @('C:\Program Files (x86)\WiX Toolset v3.14\bin', 'C:\Program Files (x86)\WiX Toolset v3.11\bin') |
        Where-Object { Test-Path -LiteralPath (Join-Path $_ 'light.exe') } | Select-Object -First 1
    if (-not $wixBin) {
        choco install wixtoolset -y --no-progress
        $wixBin = 'C:\Program Files (x86)\WiX Toolset v3.14\bin'
    }
}
$heat = Join-Path $wixBin 'heat.exe'
$candle = Join-Path $wixBin 'candle.exe'
$light = Join-Path $wixBin 'light.exe'
foreach ($t in @($heat, $candle, $light)) {
    if (-not (Test-Path -LiteralPath $t)) { Fail "WiX tool missing: $t" }
}
Write-Host "Building $Out (version $Version, bundle $BundleDir$(if ($NoCloud) { ', -dNoCloud' })) with WiX at $wixBin"

# 1. Harvest every bundle file except the authored notepatra.exe.
$harvest = Join-Path $ObjDir 'HarvestedFiles.wxs'
& $heat dir $BundleDir -cg HarvestedComponents -dr INSTALLFOLDER -var var.SourceDir `
    -gg -g1 -sfrag -srd -sreg -scom `
    -t installers\heat-exclude-main-exe.xsl -out $harvest
if ($LASTEXITCODE -ne 0) { Fail "heat.exe failed (exit $LASTEXITCODE) for $BundleDir" }

# 2. No file may be both authored in windows.wxs and harvested.
$ns = @{ w = 'http://schemas.microsoft.com/wix/2006/wi' }
$authored = @(Select-Xml -Path installers\windows.wxs -XPath '//w:File/@Source' -Namespace $ns |
    ForEach-Object { $_.Node.Value.ToLowerInvariant() })
$harvested = @(Select-Xml -Path $harvest -XPath '//w:File/@Source' -Namespace $ns |
    ForEach-Object { $_.Node.Value.ToLowerInvariant() })
$components = @(Select-Xml -Path $harvest -XPath '//w:Component/@Id' -Namespace $ns | ForEach-Object { $_.Node.Value })
$refs = @(Select-Xml -Path $harvest -XPath '//w:ComponentRef/@Id' -Namespace $ns | ForEach-Object { $_.Node.Value })
$bundleFiles = @(Get-ChildItem -LiteralPath $BundleDir -Recurse -File -Force)
Write-Host "harvested $($harvested.Count) files ($($bundleFiles.Count) in the bundle, $($authored.Count) authored in windows.wxs)"
if ($authored.Count -eq 0) { Fail "found no File elements in installers\windows.wxs (namespace changed?)" }
$both = @($authored | Where-Object { $harvested -contains $_ })
if ($both.Count -gt 0) { Fail "authored in windows.wxs AND harvested by heat (ICE30): $($both -join ', ')" }
if ($harvested.Count + $authored.Count -ne $bundleFiles.Count) {
    Fail "harvest + authored files ($($harvested.Count) + $($authored.Count)) != files in $BundleDir ($($bundleFiles.Count)): the heat transform dropped or added something"
}
$dangling = @($refs | Where-Object { $components -notcontains $_ })
if ($dangling.Count -gt 0 -or $refs.Count -ne $components.Count) {
    Fail "harvested ComponentGroup does not match its Components (dangling: $($dangling -join ', '))"
}

# 3. Compile. Every MSI uses the same windows.wxs; -dNoCloud flips it to Local AI.
$candleArgs = @('-nologo', '-arch', 'x64', "-dVersion=$Version", "-dSourceDir=$BundleDir",
    '-ext', 'WixUtilExtension', '-out', "$ObjDir\")
if ($NoCloud) { $candleArgs += '-dNoCloud' }
& $candle @candleArgs installers\windows.wxs $harvest
if ($LASTEXITCODE -ne 0) { Fail "candle.exe failed (exit $LASTEXITCODE) for $Out" }

# 4. Link + ICE validation. No ICE is suppressed.
& $light -nologo -ext WixUIExtension -ext WixUtilExtension -cultures:en-us `
    -out $Out (Join-Path $ObjDir 'windows.wixobj') (Join-Path $ObjDir 'HarvestedFiles.wixobj')
if ($LASTEXITCODE -ne 0) { Fail "light.exe failed (exit $LASTEXITCODE) for $Out; the partial MSI was deleted" }
if (-not (Test-Path -LiteralPath $Out -PathType Leaf)) { Fail "$Out missing after light.exe" }

$mb = [math]::Round((Get-Item -LiteralPath $Out).Length / 1MB, 2)
Write-Host "Built $Out ($mb MB)"
exit 0
