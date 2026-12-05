# windows-msi-smoke.ps1 — install a built Notepatra MSI on this machine, check
# what it installed, start the installed app, uninstall it, and check that it
# is gone. Fails (exit 1) on any mismatch; exit 2 = bad arguments.
#
#   pwsh scripts/windows-msi-smoke.ps1 -Msi notepatra-0.1.137.msi -BundleDir notepatra-win `
#        -ProductName Notepatra -ProgId Notepatra.Document -ExpectFileVersion 0.1.137.0
#
# Needs an elevated shell (the MSIs are per-machine) and a machine where this
# product is not installed. GitHub's Windows runners are both. Do not run it on
# a machine where you use Notepatra: it uninstalls the product it installed.
#
# Install: msiexec /i <msi> /qn /norestart /l*v, with NO property overrides:
# exactly what winget, SCCM and Intune run.
# Checks after install: exit code 0; no notepatra.exe was started by the silent
# install (the launch belongs to the full-UI Finish button only); every file of
# -BundleDir is in %ProgramFiles%\<ProductName> with the same size (so nothing
# was dropped from the harvest); notepatra.exe's FileVersion; the all-users
# Start Menu shortcut; the ProgId and the "Edit with <ProductName>" verb; the
# install folder on the machine PATH; HKLM\SOFTWARE\Prateek Singh\<ProductName>
# InstallDir and the Add/Remove Programs InstallLocation (both read by the
# in-app updater); then scripts/windows-launch-smoke.ps1 starts the installed
# exe. With -KindProbe <test_updater.exe>, that binary is run from inside the
# install folder (NOTEPATRA_EXPECT_INSTALL_KIND=msi) twice: as installed, and
# again with InstallDir deleted and InstallLocation emptied, which is what an
# MSI before v0.1.137 leaves; both must detect "msi". The copy is deleted
# before the uninstall.
# Uninstall: msiexec /x <msi> /qn; exit code 0; the folder, shortcut, ProgId,
# verb, InstallDir value and PATH entry are all gone.
# Each msiexec call has a timeout; 1618 (another install running) is retried.
# UNEXECUTED when written (authored on Linux); first real run is in CI.
param(
    [Parameter(Mandatory = $true)][string]$Msi,
    [Parameter(Mandatory = $true)][string]$BundleDir,
    [Parameter(Mandatory = $true)][string]$ProductName,
    [Parameter(Mandatory = $true)][string]$ProgId,
    [Parameter(Mandatory = $true)][string]$ExpectFileVersion,
    [string]$LogDir = (Join-Path ([System.IO.Path]::GetTempPath()) 'msi-smoke'),
    [int]$Seconds = 8,
    [int]$MsiexecTimeoutSec = 600,
    [string]$KindProbe = ''
)
$ErrorActionPreference = 'Stop'

if (-not (Test-Path -LiteralPath $Msi -PathType Leaf)) { Write-Host "ERROR: $Msi does not exist"; exit 2 }
if (-not (Test-Path -LiteralPath $BundleDir -PathType Container)) { Write-Host "ERROR: $BundleDir does not exist"; exit 2 }
$Msi = (Resolve-Path -LiteralPath $Msi).Path
$BundleDir = (Resolve-Path -LiteralPath $BundleDir).Path.TrimEnd('\')
New-Item -ItemType Directory -Force -Path $LogDir | Out-Null
$name = [System.IO.Path]::GetFileNameWithoutExtension($Msi)
$installLog = Join-Path $LogDir "$name-install.log"
$uninstallLog = Join-Path $LogDir "$name-uninstall.log"

$installDir = Join-Path $env:ProgramFiles $ProductName
$exe = Join-Path $installDir 'notepatra.exe'
$shortcut = Join-Path $env:ProgramData "Microsoft\Windows\Start Menu\Programs\$ProductName\$ProductName.lnk"
$progIdKey = "Registry::HKEY_LOCAL_MACHINE\SOFTWARE\Classes\$ProgId"
$editVerbKey = "Registry::HKEY_LOCAL_MACHINE\SOFTWARE\Classes\*\shell\Edit with $ProductName\command"
$markerKey = "Registry::HKEY_LOCAL_MACHINE\SOFTWARE\Prateek Singh\$ProductName"
$arpRoot = 'Registry::HKEY_LOCAL_MACHINE\SOFTWARE\Microsoft\Windows\CurrentVersion\Uninstall'
if ($KindProbe -and -not (Test-Path -LiteralPath $KindProbe -PathType Leaf)) { Write-Host "ERROR: -KindProbe $KindProbe does not exist"; exit 2 }

$failures = New-Object System.Collections.Generic.List[string]
function Check([bool]$ok, [string]$what) {
    if ($ok) { Write-Host "  ok   $what" } else { Write-Host "  FAIL $what"; $failures.Add($what) }
}
function OnMachinePath {
    $want = $installDir.TrimEnd('\')
    $entries = ([Environment]::GetEnvironmentVariable('Path', 'Machine') -split ';') |
        ForEach-Object { $_.Trim().TrimEnd('\') }
    return [bool]($entries | Where-Object { $_ -ieq $want })
}
function Invoke-Msiexec([string[]]$verb, [string]$log) {
    for ($attempt = 1; $attempt -le 3; $attempt++) {
        $argList = $verb + @('/qn', '/norestart', '/l*v', "`"$log`"")
        Write-Host "  msiexec $($argList -join ' ')"
        $p = Start-Process -FilePath msiexec.exe -ArgumentList $argList -PassThru
        $null = $p.Handle # cache the handle, or ExitCode reads back as $null after exit
        if (-not $p.WaitForExit($MsiexecTimeoutSec * 1000)) {
            & taskkill.exe /PID $p.Id /T /F | Out-Host
            Write-Host "  msiexec did not finish within ${MsiexecTimeoutSec}s"
            return -1
        }
        $code = $p.ExitCode
        if ($code -ne 1618) { return $code }
        Write-Host "  msiexec: 1618, another installation is in progress; retrying in 30 s ($attempt/3)"
        Start-Sleep -Seconds 30
    }
    return 1618
}
function Get-MarkerDir {
    $p = Get-ItemProperty -LiteralPath $markerKey -Name InstallDir -ErrorAction SilentlyContinue
    if ($p) { return [string]$p.InstallDir } else { return $null }
}
function Get-ArpEntries {
    @(Get-ChildItem -LiteralPath $arpRoot -ErrorAction SilentlyContinue |
        ForEach-Object { Get-ItemProperty -LiteralPath $_.PSPath -ErrorAction SilentlyContinue } |
        Where-Object { $_.DisplayName -eq $ProductName -and $_.WindowsInstaller -eq 1 })
}
function Invoke-KindProbe([string]$what) {
    $probe = Join-Path $installDir 'test_updater.exe'
    $env:NOTEPATRA_EXPECT_INSTALL_KIND = 'msi'
    $env:QT_QPA_PLATFORM = 'offscreen'
    $out = & $probe 2>&1
    $code = $LASTEXITCODE
    Remove-Item Env:NOTEPATRA_EXPECT_INSTALL_KIND, Env:QT_QPA_PLATFORM -ErrorAction SilentlyContinue
    $out | Where-Object { "$_" -match 'install kind|FAIL|Summary' } | ForEach-Object { Write-Host "    | $_" }
    Check ($code -eq 0) "updater detects this MSI install ($what): test_updater.exe from $installDir exit $code"
}
function Show-Log([string]$log) {
    if (-not (Test-Path -LiteralPath $log)) { Write-Host "  (no log at $log)"; return }
    Select-String -LiteralPath $log -Pattern @(
        'Property\(S\): (ProductCode|ProductVersion|UpgradeCode|INSTALLFOLDER) = ',
        'Windows Installer (installed|removed|reconfigured) the product',
        'Return value 3', '^Error \d+', 'MainEngineThread is returning') |
        Select-Object -First 40 | ForEach-Object { Write-Host "    | $($_.Line)" }
}

Write-Host "=== MSI smoke: $Msi -> $installDir ==="
if (Test-Path -LiteralPath $installDir) {
    Write-Host "::error::$installDir already exists before the install; this check needs a machine without $ProductName"
    exit 1
}

# ── install ──
$preIds = @(Get-Process -Name notepatra -ErrorAction SilentlyContinue | ForEach-Object { $_.Id })
$t0 = Get-Date
$code = Invoke-Msiexec @('/i', "`"$Msi`"") $installLog
Write-Host "  install exit code $code after $([int]((Get-Date) - $t0).TotalSeconds)s"
Show-Log $installLog
if ($code -ne 0) {
    Write-Host "::error::msiexec /i $([System.IO.Path]::GetFileName($Msi)) returned $code (0 required; 1603 = fatal error, 3010 = reboot required, -1 = timeout); log: $installLog"
    exit 1
}

# A silent install must not start the app. WixShellExec returns as soon as
# the process is created, so wait a little before looking.
Start-Sleep -Seconds 5
$started = @(Get-Process -Name notepatra -ErrorAction SilentlyContinue | Where-Object { $preIds -notcontains $_.Id })
foreach ($proc in $started) {
    $procPath = try { $proc.Path } catch { '?' }
    Write-Host "    started by the silent install: notepatra pid $($proc.Id) $procPath"
    Stop-Process -Id $proc.Id -Force -ErrorAction SilentlyContinue
}
Check ($started.Count -eq 0) "silent install started no notepatra.exe (found $($started.Count))"

Check (Test-Path -LiteralPath $exe -PathType Leaf) "installed $exe"
$missing = New-Object System.Collections.Generic.List[string]
$bundleFiles = @(Get-ChildItem -LiteralPath $BundleDir -Recurse -File -Force)
foreach ($f in $bundleFiles) {
    $rel = $f.FullName.Substring($BundleDir.Length).TrimStart('\')
    $target = Join-Path $installDir $rel
    if (-not (Test-Path -LiteralPath $target -PathType Leaf) -or (Get-Item -LiteralPath $target -Force).Length -ne $f.Length) {
        $missing.Add($rel)
    }
}
if ($missing.Count -gt 0) { Write-Host "    missing or different: $(($missing | Select-Object -First 20) -join ', ')" }
Check ($missing.Count -eq 0) "all $($bundleFiles.Count) bundle files installed with the same size"
if (Test-Path -LiteralPath $exe) {
    $fv = (Get-Item -LiteralPath $exe).VersionInfo.FileVersion
    Check ($fv -eq $ExpectFileVersion) "notepatra.exe FileVersion '$fv' = '$ExpectFileVersion'"
}
Check (Test-Path -LiteralPath $shortcut) "Start Menu shortcut $shortcut"
Check (Test-Path -LiteralPath $progIdKey) "file-association ProgId HKLM\SOFTWARE\Classes\$ProgId"
Check (Test-Path -LiteralPath $editVerbKey) "context-menu verb 'Edit with $ProductName'"
Check (OnMachinePath) "$installDir on the machine PATH"
$markerDir = Get-MarkerDir
Check ($markerDir -and $markerDir.TrimEnd('\') -ieq $installDir) "HKLM\SOFTWARE\Prateek Singh\$ProductName InstallDir = '$markerDir'"
$arp = Get-ArpEntries
foreach ($e in $arp) { Write-Host "    Add/Remove Programs: $($e.PSChildName) $($e.DisplayName) $($e.DisplayVersion) InstallLocation='$($e.InstallLocation)'" }
Check ($arp.Count -eq 1 -and "$($arp[0].InstallLocation)".TrimEnd('\') -ieq $installDir) "one Add/Remove Programs entry, InstallLocation = $installDir"

if (Test-Path -LiteralPath $exe) {
    & pwsh -NoProfile -File (Join-Path $PSScriptRoot 'windows-launch-smoke.ps1') -Exe $exe -Seconds $Seconds
    Check ($LASTEXITCODE -eq 0) "installed app starts and stays up for ${Seconds}s (windows-launch-smoke.ps1)"
}

if ($KindProbe -and (Test-Path -LiteralPath $exe)) {
    Copy-Item -LiteralPath $KindProbe -Destination (Join-Path $installDir 'test_updater.exe') -Force
    Invoke-KindProbe 'as installed'
    # What an MSI before v0.1.137 leaves: no InstallDir, empty InstallLocation.
    Remove-ItemProperty -LiteralPath $markerKey -Name InstallDir -ErrorAction SilentlyContinue
    foreach ($e in $arp) { Set-ItemProperty -LiteralPath $e.PSPath -Name InstallLocation -Value '' }
    Invoke-KindProbe 'registry as an MSI before v0.1.137 leaves it'
    Remove-Item -LiteralPath (Join-Path $installDir 'test_updater.exe') -Force
}

# Anything still running from the install folder would block the uninstall.
foreach ($proc in @(Get-Process -Name notepatra, QtWebEngineProcess -ErrorAction SilentlyContinue)) {
    $procPath = try { $proc.Path } catch { $null }
    if ($procPath -and $procPath.StartsWith($installDir + '\', [System.StringComparison]::OrdinalIgnoreCase)) {
        Write-Host "::warning::stopping $($proc.Name) (pid $($proc.Id)) still running from $installDir"
        Stop-Process -Id $proc.Id -Force -ErrorAction SilentlyContinue
    }
}

# ── uninstall ──
$t0 = Get-Date
$code = Invoke-Msiexec @('/x', "`"$Msi`"") $uninstallLog
Write-Host "  uninstall exit code $code after $([int]((Get-Date) - $t0).TotalSeconds)s"
Show-Log $uninstallLog
Check ($code -eq 0) "msiexec /x returned 0 (got $code)"
Check (-not (Test-Path -LiteralPath $installDir)) "install folder $installDir removed"
Check (-not (Test-Path -LiteralPath $shortcut)) "Start Menu shortcut removed"
Check (-not (Test-Path -LiteralPath $progIdKey)) "ProgId $ProgId removed"
Check (-not (Test-Path -LiteralPath $editVerbKey)) "context-menu verb removed"
Check (-not (Get-MarkerDir)) "InstallDir value removed"
Check ((Get-ArpEntries).Count -eq 0) "Add/Remove Programs entry removed"
Check (-not (OnMachinePath)) "$installDir removed from the machine PATH"
if (Test-Path -LiteralPath $installDir) {
    Get-ChildItem -LiteralPath $installDir -Recurse -Force | Select-Object -First 20 |
        ForEach-Object { Write-Host "    left behind: $($_.FullName)" }
}

if ($failures.Count -gt 0) {
    foreach ($f in $failures) { Write-Host "::error::MSI smoke ($([System.IO.Path]::GetFileName($Msi))): $f" }
    exit 1
}
Write-Host "MSI smoke OK: $([System.IO.Path]::GetFileName($Msi)) installed, started, uninstalled cleanly"
exit 0
