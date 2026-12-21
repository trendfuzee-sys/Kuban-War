$ErrorActionPreference = 'Stop'
Set-Location -LiteralPath $PSScriptRoot
$game = Join-Path $PSScriptRoot 'KubanWar-3.3.exe'
$part = [IO.Path]::GetRandomFileName()
try {
    [Net.ServicePointManager]::SecurityProtocol = [Net.SecurityProtocolType]::Tls12
    $repo = 'trendfuzee-sys/Kuban-War'
    $list = Invoke-RestMethod "https://api.github.com/repos/$repo/releases?per_page=30" -UserAgent 'KubanWarUpdater'
    $versions = $list | Where-Object { !$_.draft -and !$_.prerelease -and $_.tag_name -match '^petrovich-[0-9]+\.[0-9]+$' } | ForEach-Object { [version]($_.tag_name.Substring(10)) } | Sort-Object -Descending
    $v = $versions | Select-Object -First 1
    if ($v -gt [version]'3.3') {
        if ((Read-Host "Download KubanWar $v? [Y/N]") -eq 'Y') {
            $base = "https://github.com/$repo/releases/download/petrovich-$v"
            $file = "KubanWar-$v.zip"
            $client = New-Object System.Net.WebClient
            $expected = $client.DownloadString("$base/SHA256.txt").Trim() -split '\s+'
            if ($expected[0] -notmatch '^[a-f0-9]{64}$' -or $expected[1] -ne $file) { throw 'Invalid checksum file' }
            Write-Host "Downloading $file"
            $client.DownloadFile("$base/$file", (Join-Path $PSScriptRoot $part))
            if ((Get-FileHash $part -Algorithm SHA256).Hash -ne $expected[0]) { throw 'Checksum mismatch' }
            Move-Item -LiteralPath $part -Destination $file
            Read-Host "Verified. Extract $file to install. Press Enter"
            return
        }
    }
} catch { Write-Warning $_ }
finally { if (Test-Path -LiteralPath $part) { Remove-Item -LiteralPath $part } }
Start-Process -FilePath $game -WorkingDirectory $PSScriptRoot
