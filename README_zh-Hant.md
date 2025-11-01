[English](/README.md) | [ 简体中文](/README_zh-Hans.md) | [繁體中文](/README_zh-Hant.md) | [日本語](/README_ja.md) | [Deutsch](/README_de.md) | [한국어](/README_ko.md)

<div align=center>
<img src="/doc/image/logo.svg" width="400" height="150"/>
</div>

## LibDriver SHT85

[![MISRA](https://img.shields.io/badge/misra-compliant-brightgreen.svg)](/misra/README.md) [![API](https://img.shields.io/badge/api-reference-blue.svg)](https://www.libdriver.com/docs/sht85/index.html) [![License](https://img.shields.io/badge/license-MIT-brightgreen.svg)](/LICENSE)

SHT85是Sensirion同類產品中最好的濕度感測器，採用針式連接器，易於集成和更換。 它建立在一個高度準確和長期穩定的SHT3x感測器之上，該感測器是Sensirion强大的濕度和溫度平臺的覈心。 獨特的封裝設計允許與環境進行最佳的熱耦合，並與主機板上的潜在熱源解耦。 SHT85採用PTFE膜，專用於根據IP67保護感測器開口免受液體和灰塵的影響，而不影響RH訊號的回應時間。 囙此，它允許感測器在惡劣的環境條件下使用（如噴水和高粉塵暴露）。 Sensirion擁有多項專利的獨家許可，這些專利涉及在濕度感測器上使用包裝上的濾膜。 產品級的最終精度測試確保了最佳效能，使SHT85成為即使是最苛刻應用的最佳選擇。

LibDriver SHT85是LibDriver推出的SHT85的全功能驅動，該驅動提供溫濕度連續模式讀取和溫濕度單次模式讀取等功能並且它符合MISRA標準。

### 目錄

  - [說明](#說明)
  - [安裝](#安裝)
  - [使用](#使用)
    - [example basic](#example-basic)
    - [example shot](#example-shot)
  - [文檔](#文檔)
  - [貢獻](#貢獻)
  - [版權](#版權)
  - [聯繫我們](#聯繫我們)

### 說明

/src目錄包含了LibDriver SHT85的源文件。

/interface目錄包含了LibDriver SHT85與平台無關的IIC總線模板。

/test目錄包含了LibDriver SHT85驅動測試程序，該程序可以簡單的測試芯片必要功能。

/example目錄包含了LibDriver SHT85編程範例。

/doc目錄包含了LibDriver SHT85離線文檔。

/datasheet目錄包含了SHT85數據手冊。

/project目錄包含了常用Linux與單片機開發板的工程樣例。所有工程均採用shell腳本作為調試方法，詳細內容可參考每個工程裡面的README.md。

/misra目錄包含了LibDriver MISRA程式碼掃描結果。

### 安裝

參考/interface目錄下與平台無關的IIC總線模板，完成指定平台的IIC總線驅動。

將/src目錄，您使用平臺的介面驅動和您開發的驅動加入工程，如果您想要使用默認的範例驅動，可以將/example目錄加入您的工程。

### 使用

您可以參考/example目錄下的程式設計範例完成適合您的驅動，如果您想要使用默認的程式設計範例，以下是它們的使用方法。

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

### 文檔

在線文檔: [https://www.libdriver.com/docs/sht85/index.html](https://www.libdriver.com/docs/sht85/index.html)。

離線文檔: /doc/html/index.html。

### 貢獻

請參攷CONTRIBUTING.md。

### 版權

版權 (c) 2015 - 現在 LibDriver 版權所有

MIT 許可證（MIT）

特此免費授予任何獲得本軟件副本和相關文檔文件（下稱“軟件”）的人不受限制地處置該軟件的權利，包括不受限制地使用、複製、修改、合併、發布、分發、轉授許可和/或出售該軟件副本，以及再授權被配發了本軟件的人如上的權利，須在下列條件下：

上述版權聲明和本許可聲明應包含在該軟件的所有副本或實質成分中。

本軟件是“如此”提供的，沒有任何形式的明示或暗示的保證，包括但不限於對適銷性、特定用途的適用性和不侵權的保證。在任何情況下，作者或版權持有人都不對任何索賠、損害或其他責任負責，無論這些追責來自合同、侵權或其它行為中，還是產生於、源於或有關於本軟件以及本軟件的使用或其它處置。

### 聯繫我們

請聯繫lishifenging@outlook.com。