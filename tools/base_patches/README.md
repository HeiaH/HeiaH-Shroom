# Änderungen an fm1-base, nur für MYCEL

`ble_rf_pack.patch` sind zwei Commits aus [tidelands/fm1-base](https://github.com/tidelands/fm1-base) (MPL-2.0, von
Charles Vestal), auf den hier verlinkten Stand 70a04ea gelegt:

- `2cd2458`: die Starttabelle des Funkteils wird mit UPKR gepackt und erst beim Einschalten von Bluetooth entpackt.
- `6701f09`: wartet dabei auf das Display, und ein Fehler beim Entpacken lässt Bluetooth aus, statt weiterzulaufen.

`build.sh --mycel` legt sie für Geräte-Builds über `base/` und nimmt sie danach wieder weg. Der ganze neue Stand von
fm1-base kostet die m-card-Version 2,8 KB Flash, deshalb nur diese beiden. Enthält `base/` sie einmal selbst, entfällt
dieser Ordner samt `with_base_patch` in `build.sh` und `base_clean` in `tools/shroom_device.py`.
