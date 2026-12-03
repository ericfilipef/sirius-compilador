param([string]$Suite = "todas", [switch]$Gerar)

# acentos da saida do sirius.exe lidos como UTF-8
[Console]::OutputEncoding = [System.Text.UTF8Encoding]::new($false)
$utf8 = [System.Text.UTF8Encoding]::new($false)

# um nome errado nao pode passar como "0/0 passaram"
$validas = "todas", "preprocessador", "lexico", "lexico/validos", "lexico/invalidos", "sintatico", "semantico", "execucao", "exemplos"
if ($validas -notcontains $Suite) {
    Write-Host "Suite desconhecida: '$Suite'. Use: $($validas -join ', ')"
    exit 1
}

$raiz = Split-Path -Parent $PSScriptRoot
Set-Location $raiz
$exe = Join-Path $raiz "sirius.exe"
if (-not (Test-Path $exe)) {
    Write-Host "sirius.exe nao encontrado. Rode 'mingw32-make' primeiro."
    exit 1
}

# nome da suite, pasta e opcao do sirius
$suites = @(
    @{ Nome = "preprocessador";   Pasta = "testes\preprocessador";   Opcao = "--pre";    Exemplos = $false },
    @{ Nome = "lexico/validos";   Pasta = "testes\lexico\validos";   Opcao = "--tokens"; Exemplos = $false },
    @{ Nome = "lexico/invalidos"; Pasta = "testes\lexico\invalidos"; Opcao = "--tokens"; Exemplos = $false },
    @{ Nome = "sintatico";        Pasta = "testes\sintatico";        Opcao = "--arvore"; Exemplos = $false },
    @{ Nome = "semantico";        Pasta = "testes\semantico";        Opcao = "";         Exemplos = $false },
    @{ Nome = "execucao";         Pasta = "testes\execucao";         Opcao = "";         Exemplos = $false },
    @{ Nome = "exemplos";         Pasta = "exemplos";                Opcao = "--tokens"; Exemplos = $true }
)

function Escolhe($nome) {
    if ($Suite -eq "todas") { return $true }
    if ($Suite -eq "lexico") { return $nome -like "lexico/*" }
    return $nome -eq $Suite
}

$resumo = @()
$totalOk = 0
$total = 0

foreach ($s in $suites) {
    if (-not (Escolhe $s.Nome)) { continue }

    $ok = 0
    $n = 0
    $arquivos = @()
    if (Test-Path $s.Pasta) {
        $arquivos = Get-ChildItem $s.Pasta -Filter *.sir | Sort-Object Name
    }

    Write-Host "== $($s.Nome) =="
    foreach ($a in $arquivos) {
        $rel = Resolve-Path -Relative $a.FullName
        # opcao vazia = modo padrao (executa); stdin vazio para o leia nao travar
        $argumentos = @($rel)
        if ($s.Opcao) { $argumentos += $s.Opcao }
        $saida = ("" | & $exe @argumentos | Out-String) -replace "`r", ""
        $codigo = $LASTEXITCODE

        $base = $a.FullName -replace '\.sir$', ''
        $arqEsperado = "$base.esperado"
        $arqCodigo = "$base.codigo"

        if ($s.Exemplos) {
            # exemplos: nao tem .esperado, so confere 0 erros e codigo 0
            $n++
            if ($codigo -eq 0 -and $saida -match "\| 0 erros lexicos") {
                Write-Host "[OK]     $($a.Name)"
                $ok++
            } else {
                Write-Host "[FALHOU] $($a.Name) (codigo $codigo, esperado 0 e 0 erros lexicos)"
            }
            continue
        }

        if ($Gerar -and -not (Test-Path $arqEsperado)) {
            [System.IO.File]::WriteAllText($arqEsperado, $saida, $utf8)
            [System.IO.File]::WriteAllText($arqCodigo, "$codigo", $utf8)
            Write-Host "[GERADO] $($a.Name) (codigo $codigo) - confira o .esperado a mao"
        }

        $n++
        if (-not (Test-Path $arqEsperado) -or -not (Test-Path $arqCodigo)) {
            Write-Host "[FALHOU] $($a.Name) (sem .esperado/.codigo)"
            continue
        }

        $esperado = ((Get-Content $arqEsperado -Encoding UTF8 -Raw) + "").Replace("`r", "").Trim()
        $codEsperado = [int](((Get-Content $arqCodigo -Raw) + "").Trim())

        $motivos = @()
        # -cne: diferencia maiusculas de minusculas (o -ne do PowerShell ignora)
        if ($saida.Trim() -cne $esperado) { $motivos += "saida diferente" }
        if ($codigo -ne $codEsperado) { $motivos += "codigo $codigo, esperado $codEsperado" }

        if ($motivos.Count -eq 0) {
            Write-Host "[OK]     $($a.Name)"
            $ok++
        } else {
            Write-Host "[FALHOU] $($a.Name) ($($motivos -join ' / '))"
        }
    }

    $resumo += "$($s.Nome): $ok/$n"
    $totalOk += $ok
    $total += $n
}

Write-Host ""
Write-Host ($resumo -join " | ")
Write-Host "TOTAL: $totalOk/$total passaram"
if ($totalOk -ne $total) { exit 1 }
