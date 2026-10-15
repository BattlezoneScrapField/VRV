# VRV — Vacuum Recycler Variant

[English](../README.md) · [Скачать 0.0.1](https://github.com/vacterro/vacuum_recycler_variant/releases/download/v0.0.1/VRV-0.0.1.zip) · [Сообщить об ошибке](https://github.com/vacterro/vacuum_recycler_variant/issues/new/choose)

VRV — набор mission DLL для Battlezone Combat Commander, работающий с данными
Vet Strat Recycler Variant (VSR). Он добавляет скирмиши на мультиплеерных картах,
до 14 компьютерных противников, новые настройки AI и приказы своим юнитам.
Исходники основаны на публичном коде Battlezone II 1.3 и собственных дополнениях.

**0.0.1 — первый публичный тестовый релиз.** Нужны отзывы по картам, режимам
и мультиплееру.

## Что нужно

- Battlezone Combat Commander из Steam.
- Windows с Windows PowerShell 5.1 или новее.
- [VSR](https://steamcommunity.com/sharedfiles/filedetails/?id=1325933293) и
  **все восемь обязательных пакетов**, включая пакеты карт:

| Workshop ID | Пакет |
|---|---|
| 3532748119 | VSR Asset Pack |
| 1329659846 | Aegeis' VSR map pack |
| 2785557433 | FE:R Shared Asset Pack |
| 2785542655 | FE:R Hadean Asset Pack |
| 2814914461 | FE:R Cerberi Asset Pack |
| 2049956570 | ISDF Model Pack |
| 3493379153 | FE:R Scion Asset Pack |
| 2467249743 | Gravey's VSR Map Pack |

Дождись окончания загрузок Steam, один раз запусти игру и закрой её.

## Установка и запуск

1. Скачай `VRV-0.0.1.zip` из раздела Assets релиза.
2. Полностью распакуй архив вне папки `VRV` в каталоге игры.
3. Открой распакованную папку `VRV-0.0.1` и запусти `install.cmd`.
4. Оставь Steam запущенным и запускай мод через `VRV.bat` из папки игры.
5. Создай нового пилота. В Instant Action выбирай карты с префиксом `[VRV]`.

Установщик ищет игру через Steam. Путь можно указать вручную:

```powershell
.\install.cmd -BzDir "D:\SteamLibrary\steamapps\common\BZ2R"
```

Пилоты и сохранения VRV находятся в
`Документы\My Games\Battlezone Combat Commander\VRV`.
После обновления VSR переустанови VRV: карты и AI-файлы создаются из данных
на твоём компьютере. Для удаления закрой игру и запусти `uninstall.cmd`;
профиль с сохранениями останется. При ручном выборе пути передай тот же `-BzDir`.

## Что потестить

- Несколько карт, разные расы и группы союзов; победу и поражение.
- Карты FFA с большим числом баз, включая Ice Path с 14 компьютерами.
- Режимы VSR и планы AI; включённого AI Commander.
- Приказы Find Pool, Heal All и Go To; `Ctrl+Space` для Go To без ответа на огонь.
- Две и более миссии подряд за один запуск игры.
- Сетевые режимы. У всех игроков должны совпадать версия VRV и необходимые данные VSR.

Для багрепорта укажи версию, карту, режим, настройки и шаги воспроизведения.
**Закрой игру**, затем приложи `VRV\VRV.log` и последний `Battlezone*.log` из
`Документы\My Games\Battlezone Combat Commander`, а также `SHA256SUMS.txt`
из распакованного релиза. При ошибке установки скопируй текст из окна установщика.

## Ограничения

- Ответный огонь при Go To отключён в сетевой игре.
- Heal All занимает слот команды Hunt, номер 6.
- Сохранения ранних тестовых сборок несовместимы; начни новую игру.
- Часть механик VSR ещё требует игровых проверок. Подробнее — в
  [changelog](../CHANGELOG.md) и [спецификации поведения](BEHAVIOR_SPEC.md).

Авторы и источники: [CREDITS.md](../CREDITS.md), [PROVENANCE.md](PROVENANCE.md).
