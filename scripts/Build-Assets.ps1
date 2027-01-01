# builds the asset database and sound bank into build/<config>/bin, from assets/asset-dictionary.json
# sprite atlases and fonts are made from their recipes first
#
# Build-ItFliesBy.ps1 does this too, this is for when only the assets changed
param(
    [ValidateSet("Debug", "Release")]
    [string]$Config = "Debug",

    # build everything again, even if nothing changed
    [switch]$Force
)

$ProjectRoot = Split-Path -Parent $PSScriptRoot
$Preset      = $Config.ToLower()
$BinDir      = Join-Path $ProjectRoot "build\$Preset\bin"

& (Join-Path $PSScriptRoot "Set-VcpkgRoot.ps1")

Push-Location $ProjectRoot
try {
    if ($Force) {
        foreach ($Name in "asset-database.ifbdb", "asset-database.ifbsnd") {
            $Path = Join-Path $BinDir $Name
            if (Test-Path $Path) { Remove-Item $Path -Force -ErrorAction Stop }
        }
    }

    cmake --preset $Preset
    if ($LASTEXITCODE -ne 0) { throw "cmake configure failed ($Preset)" }

    cmake --build --preset $Preset --target ifb_asset_database
    if ($LASTEXITCODE -ne 0) { throw "asset build failed ($Preset)" }
}
finally {
    Pop-Location
}
