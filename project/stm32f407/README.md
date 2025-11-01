### 1. Chip

#### 1.1 Chip Info

Chip Name: STM32F407ZGT6.

Extern Oscillator: 8MHz.

UART Pin: TX/RX PA9/PA10.

IIC Pin: SCL/SDA PB8/PB9.

### 2. Development and Debugging

#### 2.1 Integrated Development Environment

LibDriver provides both Keil and IAR integrated development environment projects.

MDK is the Keil ARM project and your Keil version must be 5 or higher.Keil ARM project needs STMicroelectronics STM32F4 Series Device Family Pack and you can download from https://www.keil.com/dd2/stmicroelectronics/stm32f407zgtx.

EW is the IAR ARM project and your IAR version must be 9 or higher.

#### 2.2 Serial Port Parameter

Baud Rate: 115200.

Data Bits : 8.

Stop Bits: 1.

Parity: None.

Flow Control: None.

#### 2.3 Serial Port Assistant

We use '\n' to wrap lines.If your serial port assistant displays exceptions (e.g. the displayed content does not divide lines), please modify the configuration of your serial port assistant or replace one that supports '\n' parsing.

### 3. SHT85

#### 3.1 Command Instruction

1. Show sht85 chip and driver information.

   ```shell
   sht85 (-i | --information)
   ```

2. Show sht85 help.

   ```shell
   sht85 (-h | --help)
   ```

3. Show sht85 pin connections of the current board.

   ```shell
   sht85 (-p | --port)
   ```

4. Run sht85 register test.

   ```shell
   sht85 (-t reg | --test=reg)
   ```

5. Run sht85 read test, num is test times.

   ```shell
   sht85 (-t read | --test=read) [--times=<num>]
   ```

6. Run sht85 read function, num is read times.

   ```shell
   sht85 (-e read | --example=read) [--times=<num>]
   ```

7. Run sht85 shot function, num is read times.

   ```shell
   sht85 (-e shot | --example=shot) [--times=<num>]
   ```
   
8. Run sht85 sn function.

    ```shell
    sht85 (-e sn | --example=sn)
    ```

#### 3.2 Command Example

```shell
sht85 -i

sht85: chip is Sensirion SHT85.
sht85: manufacturer is Sensirion.
sht85: interface is IIC.
sht85: driver version is 1.0.
sht85: min supply voltage is 2.2V.
sht85: max supply voltage is 5.5V.
sht85: max current is 1.50mA.
sht85: max temperature is 105.0C.
sht85: min temperature is -40.0C.
```

```shell
sht85 -p

sht85: SCL connected to GPIOB PIN8.
sht85: SDA connected to GPIOB PIN9.
```

```shell
sht85 -t reg

sht85: chip is Sensirion SHT85.
sht85: manufacturer is Sensirion.
sht85: interface is IIC.
sht85: driver version is 1.0.
sht85: min supply voltage is 2.2V.
sht85: max supply voltage is 5.5V.
sht85: max current is 1.50mA.
sht85: max temperature is 105.0C.
sht85: min temperature is -40.0C.
sht85: start register test.
sht85: sht85_set_repeatability/sht85_get_repeatability test.
sht85: set repeatability high.
sht85: check repeatability pin ok.
sht85: set repeatability medium.
sht85: check repeatability pin ok.
sht85: set repeatability low.
sht85: check repeatability pin ok.
sht85: set art test.
sht85: check art ok.
sht85: set heater test.
sht85: enable heater.
sht85: check heater ok.
sht85: disable heater.
sht85: check heater ok.
sht85: sht85_get_status test.
sht85: check status 0x8070.
sht85: sht85_clear_status test.
sht85: check clear status ok.
sht85: sht85_get_serial_number test.
sht85: serial number is 0x44 0x14 0xDC 0x18.
sht85: finish register test.
```

```shell
sht85 -t read --times=3

sht85: chip is Sensirion SHT85.
sht85: manufacturer is Sensirion.
sht85: interface is IIC.
sht85: driver version is 1.0.
sht85: min supply voltage is 2.2V.
sht85: max supply voltage is 5.5V.
sht85: max current is 1.50mA.
sht85: max temperature is 105.0C.
sht85: min temperature is -40.0C.
sht85: start read test.
sht85: continuous read.
sht85: set low repeatability.
sht85: set rate 0.5Hz.
sht85: temperature is 30.14C.
sht85: humidity is 51.92%.
sht85: temperature is 31.05C.
sht85: humidity is 50.14%.
sht85: temperature is 31.16C.
sht85: humidity is 45.18%.
sht85: set rate 1Hz.
sht85: temperature is 31.50C.
sht85: humidity is 39.88%.
sht85: temperature is 31.42C.
sht85: humidity is 38.20%.
sht85: temperature is 31.40C.
sht85: humidity is 36.05%.
sht85: set rate 2Hz.
sht85: temperature is 31.54C.
sht85: humidity is 35.55%.
sht85: temperature is 31.50C.
sht85: humidity is 35.20%.
sht85: temperature is 31.52C.
sht85: humidity is 34.81%.
sht85: set rate 4Hz.
sht85: temperature is 31.54C.
sht85: humidity is 34.80%.
sht85: temperature is 31.57C.
sht85: humidity is 35.01%.
sht85: temperature is 31.66C.
sht85: humidity is 35.82%.
sht85: set rate 10Hz.
sht85: temperature is 31.67C.
sht85: humidity is 36.66%.
sht85: temperature is 31.67C.
sht85: humidity is 37.38%.
sht85: temperature is 31.74C.
sht85: humidity is 37.94%.
sht85: set medium repeatability.
sht85: set rate 0.5Hz.
sht85: temperature is 31.78C.
sht85: humidity is 38.57%.
sht85: temperature is 31.87C.
sht85: humidity is 39.61%.
sht85: temperature is 31.92C.
sht85: humidity is 40.52%.
sht85: set rate 1Hz.
sht85: temperature is 31.80C.
sht85: humidity is 36.48%.
sht85: temperature is 31.73C.
sht85: humidity is 35.47%.
sht85: temperature is 31.77C.
sht85: humidity is 35.04%.
sht85: set rate 2Hz.
sht85: temperature is 31.73C.
sht85: humidity is 34.69%.
sht85: temperature is 31.66C.
sht85: humidity is 35.11%.
sht85: temperature is 31.63C.
sht85: humidity is 34.94%.
sht85: set rate 4Hz.
sht85: temperature is 31.60C.
sht85: humidity is 34.69%.
sht85: temperature is 31.53C.
sht85: humidity is 34.42%.
sht85: temperature is 31.52C.
sht85: humidity is 34.29%.
sht85: set rate 10Hz.
sht85: temperature is 31.52C.
sht85: humidity is 34.04%.
sht85: temperature is 31.54C.
sht85: humidity is 34.15%.
sht85: temperature is 31.57C.
sht85: humidity is 34.77%.
sht85: set high repeatability.
sht85: set rate 0.5Hz.
sht85: temperature is 31.57C.
sht85: humidity is 35.73%.
sht85: temperature is 31.66C.
sht85: humidity is 38.61%.
sht85: temperature is 31.73C.
sht85: humidity is 41.21%.
sht85: set rate 1Hz.
sht85: temperature is 31.89C.
sht85: humidity is 42.03%.
sht85: temperature is 31.83C.
sht85: humidity is 41.40%.
sht85: temperature is 31.89C.
sht85: humidity is 40.23%.
sht85: set rate 2Hz.
sht85: temperature is 31.88C.
sht85: humidity is 38.40%.
sht85: temperature is 31.83C.
sht85: humidity is 38.38%.
sht85: temperature is 31.85C.
sht85: humidity is 38.28%.
sht85: set rate 4Hz.
sht85: temperature is 31.89C.
sht85: humidity is 38.57%.
sht85: temperature is 31.91C.
sht85: humidity is 38.79%.
sht85: temperature is 31.89C.
sht85: humidity is 39.00%.
sht85: set rate 10Hz.
sht85: temperature is 31.97C.
sht85: humidity is 39.31%.
sht85: temperature is 31.97C.
sht85: humidity is 39.38%.
sht85: temperature is 31.98C.
sht85: humidity is 39.41%.
sht85: single read.
sht85: set low repeatability.
sht85: temperature is 31.99C.
sht85: humidity is 39.49%.
sht85: temperature is 31.91C.
sht85: humidity is 38.68%.
sht85: temperature is 31.83C.
sht85: humidity is 37.80%.
sht85: set medium repeatability.
sht85: temperature is 31.87C.
sht85: humidity is 36.99%.
sht85: temperature is 31.81C.
sht85: humidity is 36.52%.
sht85: temperature is 31.84C.
sht85: humidity is 36.46%.
sht85: set high repeatability.
sht85: temperature is 31.74C.
sht85: humidity is 36.47%.
sht85: temperature is 31.67C.
sht85: humidity is 35.60%.
sht85: temperature is 31.59C.
sht85: humidity is 34.78%.
sht85: finish read test.
```

```shell
sht85 -e read --times=3

sht85: 1/3.
sht85: temperature is 30.67C.
sht85: humidity is 40.10%.
sht85: 2/3.
sht85: temperature is 30.35C.
sht85: humidity is 39.68%.
sht85: 3/3.
sht85: temperature is 30.19C.
sht85: humidity is 39.41%.
```

```shell
sht85 -e shot --times=3

sht85: 1/3.
sht85: temperature is 28.64C.
sht85: humidity is 46.00%.
sht85: 2/3.
sht85: temperature is 28.56C.
sht85: humidity is 46.06%.
sht85: 3/3.
sht85: temperature is 28.54C.
sht85: humidity is 46.27%.
```

```shell
sht85 -e sn

sht85: serial number is 0x44 0x14 0xDC 0x18.
```

```shell
sht85 -h

Usage:
  sht85 (-i | --information)
  sht85 (-h | --help)
  sht85 (-p | --port)
  sht85 (-t reg | --test=reg)
  sht85 (-t read | --test=read) [--times=<num>]
  sht85 (-e read | --example=read) [--times=<num>]
  sht85 (-e shot | --example=shot) [--times=<num>]
  sht85 (-e sn | --example=sn)
  
Options:
  -e <read | shot | sn>, --example=<read | shot | sn>
                        Run the driver example.
  -h, --help            Show the help.
  -i, --information     Show the chip information.
  -p, --port            Display the pin connections of the current board.
  -t <reg | read>, --test=<reg | read>
                        Run the driver test.
      --times=<num>     Set the running times.([default: 3])
```

