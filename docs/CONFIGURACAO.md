# LMIPTV360 — Configuração de Conta IPTV

O app carrega a playlist automaticamente no boot, nesta ordem:

## 1. Arquivo local `playlist.m3u`

Copie sua lista M3U para a pasta do app no console, com o nome `playlist.m3u`.

## 2. Arquivo `iptv-account.json`

Copie o exemplo `iptv-account.example.json` como `iptv-account.json` na pasta do app e preencha:

### Lista M3U por link
```json
{
  "type": "m3u",
  "url": "http://servidor.com/minha-lista.m3u"
}
```

### Conta Xtream Codes
```json
{
  "type": "xtream",
  "url": "http://servidor:porta",
  "user": "seu_usuario",
  "pass": "sua_senha"
}
```

Com Xtream, o app monta automaticamente o link
`/get.php?username=...&password=...&type=m3u_plus&output=mpegts` e baixa a lista.

## Prioridade

`playlist.m3u` local tem prioridade. Se existir, `iptv-account.json` é ignorado.

## Log

O resultado do carregamento aparece no log de boot (`lmiptv360.log`):
- `iptv: playlist local carregada (N itens)`
- `iptv: playlist Xtream carregada (N itens)`
- `iptv: nenhuma playlist carregada`
