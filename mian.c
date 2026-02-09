#include <msp430.h>
#include <stdint.h>

// ================= PWM (Hardware) =================
unsigned long MianFreq1 = 2100;   // 約 500Hz，P2.0 使用
uint8_t i = 0;

// --- 延遲函式 ---
void delay_ms(uint16_t ms)
{
    while (ms--) __delay_cycles(1000);   // 1 MHz
}

// ===== PWM 初始化（P2.0 / TB1.1）=====
void pwm_p20_init(void)
{
    // P2.0 → TB1.1
    P2DIR  |= BIT0;
    P2SEL0 |= BIT0;

    TB1CCR0   = MianFreq1;        // PWM period
    TB1CCR1   = 0;                // 預設 0% duty
    TB1CCTL1  = OUTMOD_7;          // Reset / Set
    TB1CTL    = TBSSEL__SMCLK | MC__UP | TBCLR;
}

// ===== 設定 PWM duty（0~100%）=====
void pwm_p20_set_duty(uint8_t percent)
{
    if (percent >= 100) {
        TB1CCR1 = TB1CCR0;     // 100%
    } else if (percent == 0) {
        TB1CCR1 = 0;           // 0%
    } else {
        TB1CCR1 = (uint16_t)(((uint32_t)(TB1CCR0 + 1) * percent + 50) / 100);
    }
}

int main(void)
{
    WDTCTL = WDTPW | WDTHOLD;
    PM5CTL0 &= ~LOCKLPM5;

    pwm_p20_init();

    while (1)
    {
        // 漸亮
        for (i = 0; i <= 100; i++) {
            pwm_p20_set_duty(i);
            delay_ms(10);
        }

        // 漸暗
        for (i = 100; i > 0; i--) {
            pwm_p20_set_duty(i);
            delay_ms(10);
        }
    }
}
