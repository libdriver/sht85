[English](/README.md) | [ 简体中文](/README_zh-Hans.md) | [繁體中文](/README_zh-Hant.md) | [日本語](/README_ja.md) | [Deutsch](/README_de.md) | [한국어](/README_ko.md)

<div align=center>
<img src="/doc/image/logo.svg" width="400" height="150"/>
</div>

## LibDriver SHT85
[![MISRA](https://img.shields.io/badge/misra-compliant-brightgreen.svg)](/misra/README.md) [![API](https://img.shields.io/badge/api-reference-blue.svg)](https://www.libdriver.com/docs/sht85/index.html) [![License](https://img.shields.io/badge/license-MIT-brightgreen.svg)](/LICENSE) 

Der SHT85 ist Sensirions erstklassiger Feuchtigkeitssensor mit Stiftanschluss für einfache Integration und Austausch. Er basiert auf dem hochpräzisen und langzeitstabilen SHT3x-Sensor, der das Herzstück von Sensirions etablierter Plattform für Feuchtigkeits- und Temperaturmessung bildet. Das einzigartige Gehäusedesign ermöglicht eine optimale thermische Ankopplung an die Umgebung und eine Entkopplung von potenziellen Wärmequellen auf der Hauptplatine. Der SHT85 verfügt über eine PTFE-Membran, die die Sensoröffnung gemäß IP67 vor Flüssigkeiten und Staub schützt, ohne die Ansprechzeit des RH-Signals zu beeinträchtigen. Dadurch ist der Sensor auch unter rauen Umgebungsbedingungen (z. B. Spritzwasser und hoher Staubbelastung) einsetzbar. Sensirion hält die Exklusivrechte an mehreren Patenten für die Verwendung einer On-Package-Filtermembran bei einem Feuchtigkeitssensor. Abschließende Genauigkeitstests auf Produktebene gewährleisten höchste Leistung und machen den SHT85 zur optimalen Wahl selbst für anspruchsvollste Anwendungen.

LibDriver SHT85 ist der voll funktionsfähige Treiber von SHT85, der von LibDriver gestartet wurde. Er bietet Funktionen zum kontinuierlichen Lesen von Temperatur und Feuchtigkeit sowie zum Lesen von Temperatur und Feuchtigkeit im Einzelmodus. LibDriver ist MISRA-konform.

### Inhaltsverzeichnis

  - [Anweisung](#Anweisung)
  - [Installieren](#Installieren)
  - [Nutzung](#Nutzung)
    - [example basic](#example-basic)
    - [example shot](#example-shot)
  - [Dokument](#Dokument)
  - [Beitrag](#Beitrag)
  - [Lizenz](#Lizenz)
  - [Kontaktieren Sie uns](#Kontaktieren-Sie-uns)

### Anweisung

/src enthält LibDriver SHT85-Quelldateien.

/interface enthält die plattformunabhängige Vorlage LibDriver SHT85 IIC.

/test enthält den Testcode des LibDriver SHT85-Treibers und dieser Code kann die erforderliche Funktion des Chips einfach testen.

/example enthält LibDriver SHT85-Beispielcode.

/doc enthält das LibDriver SHT85-Offlinedokument.

/Datenblatt enthält SHT85-Datenblatt.

/project enthält den allgemeinen Beispielcode für Linux- und MCU-Entwicklungsboards. Alle Projekte verwenden das Shell-Skript, um den Treiber zu debuggen, und die detaillierten Anweisungen finden Sie in der README.md jedes Projekts.

/misra enthält die Ergebnisse des LibDriver MISRA Code Scans.

### Installieren

Verweisen Sie auf eine plattformunabhängige IIC-Schnittstellenvorlage und stellen Sie Ihren Plattform-IIC-Treiber fertig.

Fügen Sie das Verzeichnis /src, den Schnittstellentreiber für Ihre Plattform und Ihre eigenen Treiber zu Ihrem Projekt hinzu. Wenn Sie die Standardbeispieltreiber verwenden möchten, fügen Sie das Verzeichnis /example zu Ihrem Projekt hinzu.

### Nutzung

Sie können auf die Beispiele im Verzeichnis /example zurückgreifen, um Ihren eigenen Treiber zu vervollständigen. Wenn Sie die Standardprogrammierbeispiele verwenden möchten, erfahren Sie hier, wie Sie diese verwenden.

#### example basic

```C
#include "driver_sht85_basic.h"

uint8_t res;
uint32_t i;
float temperature;
float humidity;
uint8_t sn[4];

/* basic init */
res = sht85_basic_init();
if (res != 0)
{
    return 1;
}

...
    
/* loop */
for (i = 0; i < 3; i++)
{
    /* delay 1000ms */
    sht85_interface_delay_ms(1000);

    /* read data */
    res = sht85_basic_read((float *)&temperature, (float *)&humidity);
    if (res != 0)
    {
        (void)sht85_basic_deinit();

        return 1;
    }

    /* output */
    sht85_interface_debug_print("sht85: %d/%d.\n", (uint32_t)(i + 1), (uint32_t)3);
    sht85_interface_debug_print("sht85: temperature is %0.2fC.\n", temperature);
    sht85_interface_debug_print("sht85: humidity is %0.2f%%.\n", humidity);
    
    ...
}

...

/* get serial number */
res = sht85_basic_get_serial_number(sn);
if (res != 0)
{
    sht85_basic_deinit();

    return 1;
}
sht85_interface_debug_print("sht85: serial number is 0x%02X 0x%02X 0x%02X 0x%02X.\n", sn[0], sn[1], sn[2], sn[3]);

...
    
/* basic deinit */
(void)sht85_basic_deinit();

return 0;
```

#### example shot

```C
#include "driver_sht85_shot.h"

uint8_t res;
uint32_t i;
float temperature;
float humidity;

/* shot init */
res = sht85_shot_init();
if (res != 0)
{
    return 1;
}

...
    
/* loop */
for (i = 0; i < 3; i++)
{
    /* delay 1000ms */
    sht85_interface_delay_ms(1000);

    /* read data */
    res = sht85_shot_read((float *)&temperature, (float *)&humidity);
    if (res != 0)
    {
        (void)sht85_shot_deinit();

        return 1;
    }

    /* output */
    sht85_interface_debug_print("sht85: %d/%d.\n", (uint32_t)(i + 1), (uint32_t)3);
    sht85_interface_debug_print("sht85: temperature is %0.2fC.\n", temperature);
    sht85_interface_debug_print("sht85: humidity is %0.2f%%.\n", humidity);
    
    ...
}

...
    
/* shot deinit */
(void)sht85_shot_deinit();

return 0;
```

### Dokument

Online-Dokumente: [https://www.libdriver.com/docs/sht85/index.html](https://www.libdriver.com/docs/sht85/index.html).

Offline-Dokumente: /doc/html/index.html.

### Beitrag

Bitte beachten Sie CONTRIBUTING.md.

### Lizenz

Urheberrechte © (c) 2015 - Gegenwart LibDriver Alle Rechte vorbehalten



Die MIT-Lizenz (MIT)



Hiermit wird jeder Person kostenlos die Erlaubnis erteilt, eine Kopie zu erhalten

dieser Software und zugehörigen Dokumentationsdateien (die „Software“) zu behandeln

in der Software ohne Einschränkung, einschließlich, aber nicht beschränkt auf die Rechte

zu verwenden, zu kopieren, zu modifizieren, zusammenzuführen, zu veröffentlichen, zu verteilen, unterzulizenzieren und/oder zu verkaufen

Kopien der Software und Personen, denen die Software gehört, zu gestatten

dazu eingerichtet werden, unter folgenden Bedingungen:



Der obige Urheberrechtshinweis und dieser Genehmigungshinweis müssen in allen enthalten sein

Kopien oder wesentliche Teile der Software.



DIE SOFTWARE WIRD "WIE BESEHEN" BEREITGESTELLT, OHNE JEGLICHE GEWÄHRLEISTUNG, AUSDRÜCKLICH ODER

STILLSCHWEIGEND, EINSCHLIESSLICH, ABER NICHT BESCHRÄNKT AUF DIE GEWÄHRLEISTUNG DER MARKTGÄNGIGKEIT,

EIGNUNG FÜR EINEN BESTIMMTEN ZWECK UND NICHTVERLETZUNG VON RECHTEN DRITTER. IN KEINEM FALL DARF DAS

AUTOREN ODER URHEBERRECHTSINHABER HAFTEN FÜR JEGLICHE ANSPRÜCHE, SCHÄDEN ODER ANDERE

HAFTUNG, OB AUS VERTRAG, DELIKT ODER ANDERWEITIG, ENTSTEHEND AUS,

AUS ODER IM ZUSAMMENHANG MIT DER SOFTWARE ODER DER VERWENDUNG ODER ANDEREN HANDLUNGEN MIT DER

SOFTWARE.

### Kontaktieren Sie uns

Bitte senden Sie eine E-Mail an lishifenging@outlook.com.