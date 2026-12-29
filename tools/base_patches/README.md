# Änderungen an fm1-base, nur für MYCEL

`mycel.patch` sind Commits aus [tidelands/fm1-base](https://github.com/tidelands/fm1-base) (MPL-2.0, von
Charles Vestal), auf den hier verlinkten Stand 70a04ea gelegt:

- `2cd2458`: die Starttabelle des Funkteils wird mit UPKR gepackt und erst beim Einschalten von Bluetooth entpackt.
- `6701f09`: wartet dabei auf das Display, und ein Fehler beim Entpacken lässt Bluetooth aus, statt weiterzulaufen.
- aus `b38f049`: Sinus, Exponent, Logarithmus und Wurzel mit dem Rechenbefehl der CPU (`FM_COPEX`). Der Befehl selbst
  liegt in `mycel_bsp.patch` (`chip/fm1_copex.h` aus felucca-bsp `689526b`), weil `base/bsp` ein eigenes Untermodul ist.
- aus `1d0a76a`: `cache_ram_ways = 6` ist erlaubt.
- aus `e4c1633`: `st_revert`, ein abgebrochenes Speichern lässt sich zurücknehmen (`device/storage.c`).

`build.sh --mycel` legt sie für Geräte-Builds über `base/` und nimmt sie danach wieder weg. Der ganze neue Stand von
fm1-base kostet die m-card-Version 2,8 KB Flash, deshalb nur diese. Enthält `base/` sie einmal selbst, entfällt
dieser Ordner samt `with_base_patch` in `build.sh` und `base_clean` in `tools/shroom_device.py`.
