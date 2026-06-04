
/****************************************************
 Industrial Motor Control & Predictive Diagnostics
 STM32 + FreeRTOS + DSP + PWM
****************************************************/

#include "stm32f4xx_hal.h"
#include "cmsis_os.h"
#include "arm_math.h"

TIM_HandleTypeDef htim1;
ADC_HandleTypeDef hadc1;

float motorCurrent;
float motorTemperature;
float vibrationSignal[256];
float fftOutput[256];

osThreadId sensorTaskHandle;
osThreadId controlTaskHandle;
osThreadId diagnosticTaskHandle;

void SetMotorPWM(uint16_t duty)
{
    __HAL_TIM_SET_COMPARE(&htim1, TIM_CHANNEL_1, duty);
}

void SensorTask(void const * argument)
{
    while(1)
    {
        motorCurrent = 10.5f;
        motorTemperature = 45.0f;

        for(int i=0;i<256;i++)
            vibrationSignal[i] = (float)i;

        osDelay(10);
    }
}

void DSP_FFT_Analysis(void)
{
    arm_rfft_fast_instance_f32 fft;
    arm_rfft_fast_init_f32(&fft,256);
    arm_rfft_fast_f32(&fft,vibrationSignal,fftOutput,0);
}

void DiagnosticTask(void const * argument)
{
    while(1)
    {
        DSP_FFT_Analysis();

        if(motorTemperature > 80)
        {
            // Overheating alarm
        }

        osDelay(100);
    }
}

void ControlTask(void const * argument)
{
    uint16_t pwmDuty = 500;

    while(1)
    {
        SetMotorPWM(pwmDuty);
        osDelay(5);
    }
}

int main(void)
{
    HAL_Init();

    osThreadDef(sensorTask, SensorTask, osPriorityNormal,0,512);
    sensorTaskHandle = osThreadCreate(osThread(sensorTask), NULL);

    osThreadDef(controlTask, ControlTask, osPriorityAboveNormal,0,512);
    controlTaskHandle = osThreadCreate(osThread(controlTask), NULL);

    osThreadDef(diagnosticTask, DiagnosticTask, osPriorityNormal,0,512);
    diagnosticTaskHandle = osThreadCreate(osThread(diagnosticTask), NULL);

    osKernelStart();

    while(1){}
}
