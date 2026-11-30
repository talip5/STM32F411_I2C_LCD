/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2026 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */
/* Includes ------------------------------------------------------------------*/
#include "main.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "led_driver.h"
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
#define LCD_ADDR (0x27<<1)
#define PIN_RS (1<<0)|0x01  // P0->RS
#define PIN_EN (1<<2)  // P2->E
#define BACKLIGHT_ON (1<<3) // P3->Arka Işık Kontrolul
/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
I2C_HandleTypeDef hi2c1;

/* USER CODE BEGIN PV */

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_I2C1_Init(void);


/* USER CODE BEGIN PFP */
void LCD_Send(uint8_t value,uint8_t mode);
static int16_t LCD_Test(void);
void PCF8574_Write(uint8_t data);
void LCD_Toggle_Enable(uint8_t data);
void LCD_Send_Cmd(uint8_t cmd);
void LCD_Send_Data(uint8_t data);
void LCD_Init(void);
void LCD_Print(char *str);
void LCD_Set_Cursor(uint8_t row,uint8_t col);
void LCD_Send_Nibble(uint8_t nibble);
uint8_t LCD_Read_Nibble(void);
uint8_t Create_Byte_From_4Pins(uint8_t pin0, uint8_t pin1, uint8_t pin2, uint8_t pin3);

static uint16_t number;
static uint16_t number1;
HAL_StatusTypeDef status;
uint8_t karakter;
uint8_t address;
uint8_t nibble_read;
uint8_t nibble;
uint8_t result;
uint8_t pin_read;
/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{

  /* USER CODE BEGIN 1 */

  /* USER CODE END 1 */

  /* MCU Configuration--------------------------------------------------------*/

  /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
  HAL_Init();

  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* Configure the system clock */
  SystemClock_Config();

  /* USER CODE BEGIN SysInit */

  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_I2C1_Init();  //I2C biriminin hazır olduğundan emin olun
  /* USER CODE BEGIN 2 */

  led_init();
  LCD_Send_Nibble(0x0F);
  LCD_Read_Nibble();
  nibble_read=nibble;
  Create_Byte_From_4Pins(1,0,0,1);
  pin_read=result;

  LCD_Init();  // Ekranı başlat
  LCD_Set_Cursor(0,0); // 1.satır, 0. sütun
  LCD_Print("STM32 I2C LCD1");
  LCD_Set_Cursor(1,2); // 2.satır, 2. sütun
  LCD_Print("77!35");
  LCD_Test();
  number=0x20;

  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
  }
  /* USER CODE END 3 */
}

/*
 * Kod Yazarken Çok Kritik Bir Detay (R/W Bit Kaydırma Hatası)
Mikrodenetleyici kodlarında (özellikle HAL veya LL kütüphanelerinde) I2C fonksiyonunu çağırırken sıklıkla yapılan bir hata vardır:

7-bitlik Adres: Yukarıda bulduğumuz 0x27 veya 0x3F asıl cihaz adresidir.

Fonksiyona Verilecek Değer: Birçok kütüphane (örneğin STM32 HAL sürücüleri), okuma/yazma yönü bitini (R/W bit) otomatik ekleyebilmek için bu 7-bitlik adresin 1 bit sola kaydırılmış halini (0x27 << 1 yani 0x4E) ister.

Eğer adresi koda doğrudan ham haliyle (0x27) yazıp çalışmazsa, adresi bir bit sola kaydırarak (0x4E) denemek veya kullanılan kütüphanenin bu kaydırmayı otomatik yapıp yapmadığını kontrol etmek hayat kurtarır.
 */

int16_t LCD_Test() {
	extern HAL_StatusTypeDef status;
	status = HAL_I2C_IsDeviceReady(&hi2c1, (0x27 << 1), 4, 100);
	//status = HAL_I2C_IsDeviceReady(&hi2c1, (0x4E), 1, 100);
	if (HAL_OK == status) {
		number1=(0x27);
	} else {
		number1=(0x22);
	}
}

// PCF8574'e 1 byte veri gönderen yardımcı fonksiyon
void PCF8574_Write(uint8_t data)
{
uint8_t i2c_data=data | BACKLIGHT_ON; // Arka ışığı sürekli açık tutuyoruz
HAL_I2C_Master_Transmit(&hi2c1, LCD_ADDR, &i2c_data, 1, 100);
}

//Enable (E) pinine tetikleme(palse) veren fonksiyon
void LCD_Toggle_Enable(uint8_t data)
{
PCF8574_Write(data | PIN_EN);  // E=1
HAL_Delay(1);         // HD44780'in algılaması için kısa bekleme
PCF8574_Write(data & ~PIN_EN);  // E=0
HAL_Delay(1);
}


void LCD_Send(uint8_t value,uint8_t mode)
{
	//1.Aşama : Yüksek 4 bit (Upper Nibble) gönderimi
uint8_t high_nibble=(value & 0xF0) | mode;
//PCF8574_Write(high_nibble);
LCD_Toggle_Enable(high_nibble);

	//2.Aşama : Düşük 4 bit (Lower Nibble) gönderimi
uint8_t low_nibble=((value<<4)& 0xF0) | mode;
//PCF8574_Write(low_nibble);
LCD_Toggle_Enable(low_nibble);
}

//Kolay kullanım için sarmalayıcı fonksiyonlar
void LCD_Send_Cmd(uint8_t cmd)
{
	LCD_Send(cmd, 0);  // RS=0 (Komut modu)
	//LCD_Send(cmd, ~PIN_RS);
}

void LCD_Send_Data(uint8_t data)
{
	LCD_Send(data,PIN_RS);  // RS=PIN_RS(Veri modu)
}

void LCD_Init(void)
{
	HAL_Delay(50); //Ekranın kendine gelmesi için güç açılış beklemesi

	// 4-bit moduna geçiş sekansı (HDA44780 dökümanına göre)
	LCD_Send_Cmd(0x03);
	HAL_Delay(5);
	LCD_Send_Cmd(0x03);
	HAL_Delay(1);
	LCD_Send_Cmd(0X03);
	HAL_Delay(10);
	LCD_Send_Cmd(0X02);  // Tam olarak 4-bit modunu aktif et

	// Ekran konfigürasyonu
	LCD_Send_Cmd(0X28); // 2 Satır, 5x8 font, 4-bit arabirimi
	LCD_Send_Cmd(0X0C); // Ekranı açık, imleç kapalı, kırpışma kapalı
	LCD_Send_Cmd(0X06); // Giriş modu: Yazıldıkça imleci sağa kaydır
	LCD_Send_Cmd(0X01); //Ekranı temizle (Clear Display)
	HAL_Delay(2);
}

// Ekrana string (yazı) yazdırma fonksiyonu
void LCD_Print(char *str)
{
	while(*str){
		LCD_Send_Data((uint8_t )*str);
		karakter=(uint8_t )*str;
		str++;
	}
}


//İmleç konumlandırma fonksiyonu
void LCD_Set_Cursor(uint8_t row,uint8_t col)
{
	//uint8_t address=(row==0)? (0x80+col):(0xC0+col);
	address=(row==0)? (0x80+col):(0xC0+col);
	LCD_Send_Cmd(address);
}

void LCD_Send_Nibble(uint8_t nibble){
	//Veri pinlerine nibble aktar ( D4-D7 )
	HAL_GPIO_WritePin(GPIOD, GPIO_PIN_15,(nibble>>0)&0x01);



	HAL_GPIO_WritePin(GPIOD, GPIO_PIN_14,(nibble>>1)&0x01);
	HAL_GPIO_WritePin(GPIOD, GPIO_PIN_13,(nibble>>2)&0x01);
	HAL_GPIO_WritePin(GPIOD, GPIO_PIN_12,(nibble>>3)&0x01);
}


uint8_t LCD_Read_Nibble(void) {
    nibble = 0;

    // Önceki pin eşleştirme mantığına göre (PD15: 0. bit, PD12: 3. bit)
    if (HAL_GPIO_ReadPin(GPIOD, GPIO_PIN_15) == GPIO_PIN_SET) {
        nibble |= (1 << 0); // 0. biti 1 yap
    }
    if (HAL_GPIO_ReadPin(GPIOD, GPIO_PIN_14) == GPIO_PIN_SET) {
        nibble |= (1 << 1); // 1. biti 1 yap
    }
    if (HAL_GPIO_ReadPin(GPIOD, GPIO_PIN_13) == GPIO_PIN_SET) {
        nibble |= (1 << 2); // 2. biti 1 yap
    }
    if (HAL_GPIO_ReadPin(GPIOD, GPIO_PIN_12) == GPIO_PIN_SET) {
        nibble |= (1 << 3); // 3. biti 1 yap
    }

    return nibble; // Geriye 4 bitlik (0-15 arası) bir uint8_t değer döndürür
}

uint8_t Create_Byte_From_4Pins(uint8_t pin0, uint8_t pin1, uint8_t pin2, uint8_t pin3) {
    result = 0;

    result |= (pin0 & 0x01) << 0; // 1. pin -> 0. pozisyon
    result |= (pin1 & 0x01) << 1; // 2. pin -> 1. pozisyon
    result |= (pin2 & 0x01) << 2; // 3. pin -> 2. pozisyon
    result |= (pin3 & 0x01) << 3; // 4. pin -> 3. pozisyon

    return result;
}

/**
 * @brief System Clock Configuration
  * @retval None
  */
void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  /** Configure the main internal regulator output voltage
  */
  __HAL_RCC_PWR_CLK_ENABLE();
  __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE1);

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_NONE;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_HSI;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_0) != HAL_OK)
  {
    Error_Handler();
  }
}

/**
  * @brief I2C1 Initialization Function
  * @param None
  * @retval None
  */
static void MX_I2C1_Init(void)
{

  /* USER CODE BEGIN I2C1_Init 0 */

  /* USER CODE END I2C1_Init 0 */

  /* USER CODE BEGIN I2C1_Init 1 */

  /* USER CODE END I2C1_Init 1 */
  hi2c1.Instance = I2C1;
  hi2c1.Init.ClockSpeed = 100000;
  hi2c1.Init.DutyCycle = I2C_DUTYCYCLE_2;
  hi2c1.Init.OwnAddress1 = 0;
  hi2c1.Init.AddressingMode = I2C_ADDRESSINGMODE_7BIT;
  hi2c1.Init.DualAddressMode = I2C_DUALADDRESS_DISABLE;
  hi2c1.Init.OwnAddress2 = 0;
  hi2c1.Init.GeneralCallMode = I2C_GENERALCALL_DISABLE;
  hi2c1.Init.NoStretchMode = I2C_NOSTRETCH_DISABLE;
  if (HAL_I2C_Init(&hi2c1) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN I2C1_Init 2 */

  /* USER CODE END I2C1_Init 2 */

}

/**
  * @brief GPIO Initialization Function
  * @param None
  * @retval None
  */
static void MX_GPIO_Init(void)
{
  /* USER CODE BEGIN MX_GPIO_Init_1 */

  /* USER CODE END MX_GPIO_Init_1 */

  /* GPIO Ports Clock Enable */
  __HAL_RCC_GPIOB_CLK_ENABLE();

  /* USER CODE BEGIN MX_GPIO_Init_2 */

  /* USER CODE END MX_GPIO_Init_2 */
}

/* USER CODE BEGIN 4 */

/* USER CODE END 4 */

/**
  * @brief  This function is executed in case of error occurrence.
  * @retval None
  */
void Error_Handler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
  /* User can add his own implementation to report the HAL error return state */
  __disable_irq();
  while (1)
  {
  }
  /* USER CODE END Error_Handler_Debug */
}
#ifdef USE_FULL_ASSERT
/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: assert_param error line source number
  * @retval None
  */
void assert_failed(uint8_t *file, uint32_t line)
{
  /* USER CODE BEGIN 6 */
  /* User can add his own implementation to report the file name and line number,
     ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */
