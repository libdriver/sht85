### 1. Board

#### 1.1 Board Info

Board Name: Raspberry Pi 4B.

IIC Pin: SCL/SDA GPIO3/GPIO2.

### 2. Install

#### 2.1 Dependencies

Install the necessary dependencies.

```shell
sudo apt-get install libgpiod-dev pkg-config cmake -y
```

#### 2.2 Makefile

Build the project.

```shell
make
```

Install the project and this is optional.

```shell
sudo make install
```

Uninstall the project and this is optional.

```shell
sudo make uninstall
```

#### 2.3 CMake

Build the project.

```shell
mkdir build && cd build 
cmake .. 
make
```

Install the project and this is optional.

```shell
sudo make install
```

Uninstall the project and this is optional.

```shell
sudo make uninstall
```

Test the project and this is optional.

```shell
make test
```

Find the compiled library in CMake. 

```cmake
find_package(sht85 REQUIRED)
```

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

7. Run sht85 sn function.

    ```shell
    sht85 (-e sn | --example=sn)
    ```

#### 3.2 Command Example

```shell
./sht85 -i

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
./sht85 -p

sht85: SCL connected to GPIO3(BCM).
sht85: SDA connected to GPIO2(BCM).
```

```shell
./sht85 -t reg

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
./sht85 -t read --times=3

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
sht85: temperature is 27.05C.
sht85: humidity is 40.35%.
sht85: temperature is 27.82C.
sht85: humidity is 40.01%.
sht85: temperature is 28.24C.
sht85: humidity is 39.28%.
sht85: set rate 1Hz.
sht85: temperature is 28.63C.
sht85: humidity is 38.25%.
sht85: temperature is 28.78C.
sht85: humidity is 38.01%.
sht85: temperature is 29.06C.
sht85: humidity is 37.52%.
sht85: set rate 2Hz.
sht85: temperature is 29.08C.
sht85: humidity is 37.24%.
sht85: temperature is 29.16C.
sht85: humidity is 36.93%.
sht85: temperature is 29.26C.
sht85: humidity is 36.75%.
sht85: set rate 4Hz.
sht85: temperature is 29.29C.
sht85: humidity is 36.60%.
sht85: temperature is 29.26C.
sht85: humidity is 36.61%.
sht85: temperature is 29.33C.
sht85: humidity is 36.61%.
sht85: set rate 10Hz.
sht85: temperature is 29.34C.
sht85: humidity is 36.59%.
sht85: temperature is 29.40C.
sht85: humidity is 36.48%.
sht85: temperature is 29.49C.
sht85: humidity is 36.44%.
sht85: set medium repeatability.
sht85: set rate 0.5Hz.
sht85: temperature is 29.46C.
sht85: humidity is 36.34%.
sht85: temperature is 29.46C.
sht85: humidity is 36.21%.
sht85: temperature is 29.58C.
sht85: humidity is 35.98%.
sht85: set rate 1Hz.
sht85: temperature is 29.71C.
sht85: humidity is 35.70%.
sht85: temperature is 29.75C.
sht85: humidity is 35.67%.
sht85: temperature is 29.81C.
sht85: humidity is 35.63%.
sht85: set rate 2Hz.
sht85: temperature is 29.84C.
sht85: humidity is 35.50%.
sht85: temperature is 29.91C.
sht85: humidity is 35.44%.
sht85: temperature is 29.89C.
sht85: humidity is 35.41%.
sht85: set rate 4Hz.
sht85: temperature is 29.93C.
sht85: humidity is 35.25%.
sht85: temperature is 29.92C.
sht85: humidity is 35.26%.
sht85: temperature is 29.93C.
sht85: humidity is 35.23%.
sht85: set rate 10Hz.
sht85: temperature is 29.92C.
sht85: humidity is 35.15%.
sht85: temperature is 29.89C.
sht85: humidity is 35.07%.
sht85: temperature is 29.95C.
sht85: humidity is 35.03%.
sht85: set high repeatability.
sht85: set rate 0.5Hz.
sht85: temperature is 30.04C.
sht85: humidity is 34.95%.
sht85: temperature is 29.93C.
sht85: humidity is 34.88%.
sht85: temperature is 29.97C.
sht85: humidity is 34.91%.
sht85: set rate 1Hz.
sht85: temperature is 29.99C.
sht85: humidity is 34.76%.
sht85: temperature is 30.04C.
sht85: humidity is 34.81%.
sht85: temperature is 30.05C.
sht85: humidity is 34.80%.
sht85: set rate 2Hz.
sht85: temperature is 30.08C.
sht85: humidity is 34.85%.
sht85: temperature is 30.07C.
sht85: humidity is 34.72%.
sht85: temperature is 30.12C.
sht85: humidity is 34.74%.
sht85: set rate 4Hz.
sht85: temperature is 30.15C.
sht85: humidity is 34.79%.
sht85: temperature is 30.14C.
sht85: humidity is 34.70%.
sht85: temperature is 30.18C.
sht85: humidity is 34.70%.
sht85: set rate 10Hz.
sht85: temperature is 30.25C.
sht85: humidity is 34.51%.
sht85: temperature is 30.19C.
sht85: humidity is 34.66%.
sht85: temperature is 30.19C.
sht85: humidity is 34.67%.
sht85: finish read test.
```

```shell
./sht85 -e read --times=3

sht85: 1/3.
sht85: temperature is 28.37C.
sht85: humidity is 37.65%.
sht85: 2/3.
sht85: temperature is 28.33C.
sht85: humidity is 37.83%.
sht85: 3/3.
sht85: temperature is 28.29C.
sht85: humidity is 37.92%.
```

```shell
./sht85 -e sn

sht85: serial number is 0x44 0x14 0xDC 0x18.
```

```shell
./sht85 -h

Usage:
  sht85 (-i | --information)
  sht85 (-h | --help)
  sht85 (-p | --port)
  sht85 (-t reg | --test=reg)
  sht85 (-t read | --test=read) [--times=<num>]
  sht85 (-e read | --example=read) [--times=<num>]
  sht85 (-e sn | --example=sn)

Options:
  -e <read | sn>, --example=<read | sn>
                        Run the driver example.
  -h, --help            Show the help.
  -i, --information     Show the chip information.
  -p, --port            Display the pin connections of the current board.
  -t <reg | read>, --test=<reg | read>
                        Run the driver test.
      --times=<num>     Set the running times.([default: 3])
```

