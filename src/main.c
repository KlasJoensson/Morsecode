#include <zephyr/kernel.h>
#include <zephyr/device.h>
#include <zephyr/drivers/gpio.h>
#include <zephyr/logging/log.h>
#include <zephyr/drivers/uart.h>

/* Get LED0 from devicetree using alias */
#define LED0_NODE DT_ALIAS(led0)

/* GPIO specification from devicetree */
static const struct gpio_dt_spec led0 = GPIO_DT_SPEC_GET(LED0_NODE, gpios);
static uint8_t tx_buf[] =   {"Morse code\r\n"
                             "Press any key keyboard to send that as mores code on LEDS 0 \r\n"};
static uint8_t rx_buf[RECEIVE_BUFF_SIZE] = {0};

static void uart_cb(const struct device *dev, struct uart_event *evt, void *user_data)
{
    switch (evt->type) {

	case UART_RX_RDY:
		if ((evt->data.rx.len) == 1) {
            char key = evt->data.rx.buf[evt->data.rx.offset];
			switch (key) {
            case 'A':
            case 'a':
                LOG_INF("Sending A")
                short_blink();
                long_blink();
                break;
            case 'B':
            case 'b':
                LOG_INF("Sending B")
                long_blink();
                short_blink();
                short_blink();
                short_blink();
                break;
            case 'C':
            case 'c':
                LOG_INF("Sending C")
                long_blink();
                short_blink();
                long_blink();
                short_blink();
                break;
            default:
                break;
            }
		}
		break;
	case UART_RX_DISABLED:
		uart_rx_enable(dev, rx_buf, sizeof rx_buf, RECEIVE_TIMEOUT);
		break;

	default:
		break;
	}
}

static void short_blink(void) {
    gpio_pin_toggle_dt(&led0);
    k_msleep(250)
    gpio_pin_toggle_dt(&led0);
    k_msleep(250)
    LOG_INF("*")
}

static void long_blink(void) {
    gpio_pin_toggle_dt(&led0);
    k_msleep(750)
    gpio_pin_toggle_dt(&led0);
    k_msleep(250)
    LOG_INF("-")
}

int main(void)
{
    /* Check if LED device is ready */
	if (!device_is_ready(led0.port)) {
		LOG_ERR("LED device not ready");
		return -1;
	}
	
	if (!device_is_ready(uart)){
		LOG_ERR("UART device not ready");
		return -1;
	}

	int ret = gpio_pin_configure_dt(&led0, GPIO_OUTPUT_ACTIVE);
	if (ret < 0) {
		LOG_ERR("Failed to configure LED0 pin (error %d)", ret);
		return -1;
	}
	
	ret = uart_callback_set(uart, uart_cb, NULL);
	if (ret) {
		LOG_ERR("Failed to set UART callback (error %d)", ret);
		return -1;
	}

	ret = uart_tx(uart, tx_buf, sizeof(tx_buf), SYS_FOREVER_US);
	if (ret) {
		LOG_ERR("Failed to send message (error %d)", ret);
		return -1;
	}
	
	ret = uart_rx_enable(uart ,rx_buf,sizeof rx_buf,RECEIVE_TIMEOUT);
	if (ret) {
		LOG_ERR("Failed to receive message (error %d)", ret);
		return -1;
	}

	LOG_INF("Morse code started");

    return 0;
}
