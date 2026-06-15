#include <zephyr/kernel.h>
#include <zephyr/device.h>
#include <zephyr/drivers/gpio.h>
#include <zephyr/logging/log.h>
#include <zephyr/drivers/uart.h>

LOG_MODULE_REGISTER(main, LOG_LEVEL_INF);

/* Get LED0 from devicetree using alias */
#define LED0_NODE DT_ALIAS(led0)
#define UART0_NODE DT_NODELABEL(uart0)
#define RECEIVE_BUFF_SIZE 		10
#define RECEIVE_TIMEOUT 		100
#define THREAD0_STACKSIZE   	512
#define WORQ_THREAD_STACK_SIZE 	512
#define THREAD0_PRIORITY 		2
#define WORKQ_PRIORITY	 		4

/* GPIO specification from devicetree */
static const struct gpio_dt_spec led0 = GPIO_DT_SPEC_GET(LED0_NODE, gpios);
const struct device *uart= DEVICE_DT_GET(UART0_NODE);
static uint8_t tx_buf[] =   {"Morse code\r\n"
  "Press any key keyboard to send that as Mores code on LED 0 \r\n"};
static uint8_t rx_buf[RECEIVE_BUFF_SIZE] = {0};

static const void short_blink(void) {
	gpio_pin_toggle_dt(&led0);
	k_msleep(250);
	gpio_pin_toggle_dt(&led0);
	k_msleep(250);
}

static const void long_blink(void) {
	gpio_pin_toggle_dt(&led0);
	k_msleep(750);
	gpio_pin_toggle_dt(&led0);
	k_msleep(250);
}

struct letter {
	char key;
};

K_MSGQ_DEFINE(letters, sizeof(struct letter), 10, 1);

void blink(char key) {
	
	switch (key) {
	case 'A':
	case 'a':
		LOG_INF("Sending A");
		short_blink();
		long_blink();
		break;
	case 'B':
	case 'b':
		LOG_INF("Sending B");
		long_blink();
		short_blink();
		short_blink();
		short_blink();
		break;
	case 'C':
	case 'c':
		LOG_INF("Sending C");
		long_blink();
		short_blink();
		long_blink();
		short_blink();
		break;
	case 'D':
	case 'd':
		LOG_INF("Sending D");
		long_blink();
		short_blink();
		short_blink();
		break;
	case 'E':
	case 'e':
		LOG_INF("Sending E");
		short_blink();
		break;
	case 'F':
	case 'f':
		LOG_INF("Sending F");
		short_blink();
		short_blink();
		long_blink();
		short_blink();
		break;
	case 'G':
	case 'g':
		LOG_INF("Sending G");
		long_blink();
		long_blink();
		short_blink();
		break;
	case 'H':
	case 'h':
		LOG_INF("Sending H");
		short_blink();
		short_blink();
		short_blink();
		short_blink();
		break;
	case 'I':
	case 'i':
		LOG_INF("Sending I");
		short_blink();
		short_blink();
		break;
	case 'J':
	case 'j':
		LOG_INF("Sending J");
		short_blink();
		long_blink();
		long_blink();
		long_blink();
		break;
	case 'K':
	case 'k':
		LOG_INF("Sending K");
		long_blink();
		short_blink();
		long_blink();
		break;
	case 'L':
	case 'l':
		LOG_INF("Sending L");
		short_blink();
		long_blink();
		short_blink();
		short_blink();
		break;
	case 'M':
	case 'm':
		LOG_INF("Sending M");
		long_blink();
		long_blink();
		break;
	case 'N':
	case 'n':
		LOG_INF("Sending N");
		long_blink();
		short_blink();
		break;
	case 'O':
	case 'o':
		LOG_INF("Sending O");
		long_blink();
		long_blink();
		long_blink();
		break;
	case 'P':
	case 'p':
		LOG_INF("Sending P");
		short_blink();
		long_blink();
		long_blink();
		short_blink();
		break;
	case 'Q':
	case 'q':
		LOG_INF("Sending Q");
		long_blink();
		long_blink();
		short_blink();
		long_blink();
		break;
	case 'R':
	case 'r':
		LOG_INF("Sending R");
		short_blink();
		long_blink();
		short_blink();
		break;
	case 'S':
	case 's':
		LOG_INF("Sending S");
		short_blink();
		short_blink();
		short_blink();
		break;
	case 'T':
	case 't':
		LOG_INF("Sending T");
		long_blink();
		break;
	case 'U':
	case 'u':
		LOG_INF("Sending U");
		short_blink();
		short_blink();
		long_blink();
		break;
	case 'V':
	case 'v':
		LOG_INF("Sending V");
		short_blink();
		short_blink();
		short_blink();
		long_blink();
		break;
	case 'W':
	case 'w':
		LOG_INF("Sending W");
		short_blink();
		long_blink();
		long_blink();
		break;
	case 'X':
	case 'x':
		LOG_INF("Sending X");
		long_blink();
		short_blink();
		short_blink();
		long_blink();
		break;
	case 'Y':
	case 'y':
		LOG_INF("Sending Y");
		long_blink();
		short_blink();
		long_blink();
		long_blink();
		break;
	case 'Z':
	case 'z':
		LOG_INF("Sending Z");
		long_blink();
		long_blink();
		short_blink();
		short_blink();
		break;
	case '1':
		LOG_INF("Sending 1");
		short_blink();
		long_blink();
		long_blink();
		long_blink();
		long_blink();
		break;
	case '2':
		LOG_INF("Sending 2");
		short_blink();
		short_blink();
		long_blink();
		long_blink();
		long_blink();
		break;
	case '3':
		LOG_INF("Sending 3");
		short_blink();
		short_blink();
		short_blink();
		long_blink();
		long_blink();
		break;
	case '4':
		LOG_INF("Sending 4");
		short_blink();
		short_blink();
		short_blink();
		short_blink();
		long_blink();
		break;
	case '5':
		LOG_INF("Sending 5");
		short_blink();
		short_blink();
		short_blink();
		short_blink();
		short_blink();
		break;
	case '6':
		LOG_INF("Sending 6");
		long_blink();
		short_blink();
		short_blink();
		short_blink();
		short_blink();
		break;
	case '7':
		LOG_INF("Sending 7");
		long_blink();
		long_blink();
		short_blink();
		short_blink();
		short_blink();
		break;
	case '8':
		LOG_INF("Sending 8");
		long_blink();
		long_blink();
		long_blink();
		short_blink();
		short_blink();
		break;
	case '9':
		LOG_INF("Sending 9");
		long_blink();
		long_blink();
		long_blink();
		long_blink();
		short_blink();
		break;
	case '0':
		LOG_INF("Sending 0");
		long_blink();
		long_blink();
		long_blink();
		long_blink();
		long_blink();
		break;
	case '?':
		LOG_INF("Sending ?");
		short_blink();
		short_blink();
		long_blink();
		long_blink();
		short_blink();
		short_blink();
		break;
	case '!':
		LOG_INF("Sending !");
		short_blink();
		short_blink();
		long_blink();
		long_blink();
		short_blink();
		break;
	case ',':
		LOG_INF("Sending ,");
		long_blink();
		long_blink();
		short_blink();
		short_blink();
		long_blink();
		long_blink();
		break;
	case '.':
		LOG_INF("Sending .");
		short_blink();
		long_blink();
		short_blink();
		long_blink();
		short_blink();
		long_blink();
		break;
	case '-':
		LOG_INF("Sending -");
		long_blink();
		short_blink();
		short_blink();
		short_blink();
		short_blink();
		long_blink();
		break;
	case '(':
		LOG_INF("Sending (");
		long_blink();
		short_blink();
		long_blink();
		long_blink();
		short_blink();
		break;
	case ')':
		LOG_INF("Sending )");
		long_blink();
		short_blink();
		long_blink();
		long_blink();
		short_blink();
		long_blink();
		break;
	case '@':
		LOG_INF("Sending @ (punctuation mark)");
		short_blink();
		long_blink();
		short_blink();
		long_blink();
		short_blink();
		long_blink();
		/*
		LOG_INF("Sending @ (procedure sign: End of transition)");
		short_blink();
		short_blink();
		short_blink();
		long_blink();
		short_blink();
		long_blink();
		*/
		break;
	case '/':
		LOG_INF("Sending /");
		long_blink();
		short_blink();
		short_blink();
		long_blink();
		short_blink();
		break;
	case '%':
		LOG_INF("Sending %%");
		short_blink();
		long_blink();
		long_blink();
		short_blink();
		short_blink();
		break;
	case '"':
		LOG_INF("Sending \"");
		short_blink();
		long_blink();
		short_blink();
		short_blink();
		long_blink();
		short_blink();
		break;
	case '\'':
		LOG_INF("Sending '");
		short_blink();
		long_blink();
		long_blink();
		long_blink();
		long_blink();
		short_blink();
		break;
	case ';':
		LOG_INF("Sending ;");
		long_blink();
		short_blink();
		long_blink();
		short_blink();
		long_blink();
		short_blink();
		break;
	case ':':
		LOG_INF("Sending :");
		long_blink();
		long_blink();
		long_blink();
		short_blink();
		short_blink();
		short_blink();
		break;
	case '=':
		LOG_INF("Sending = (section separator)");
		long_blink();
		short_blink();
		short_blink();
		short_blink();
		long_blink();
		break;
	case '+':
		LOG_INF("Sending + (end sign)");
		short_blink();
		long_blink();
		short_blink();
		long_blink();
		short_blink();
		break;
	case '#':
		LOG_INF("Sending # (distinguishing mark)");
		short_blink();
		long_blink();
		short_blink();
		short_blink();
		long_blink();
		break;
	case '§':
		LOG_INF("Sending § (understood sign/verified)");
		short_blink();
		short_blink();
		short_blink();
		long_blink();
		short_blink();
		break;
	case '~':
		LOG_INF("Sending ~ (listening sign)");
		long_blink();
		short_blink();
		long_blink();
		short_blink();
		long_blink();
		break;
	case '_':
		LOG_INF("Sending @ (procedure sign: End of transition)");
		short_blink();
		short_blink();
		short_blink();
		long_blink();
		short_blink();
		long_blink();
		break;
	default:
		char str[2] = {key, '\0'};
		char key_str[5] = "";
		strcpy(key_str,str);
		LOG_INF("Not implemented: '%s'", key_str);
		break;
	}
}

static void uart_cb(const struct device *dev, struct uart_event *evt, void *user_data)
{
	switch (evt->type) {

	case UART_RX_RDY:
		if ((evt->data.rx.len) == 1) {
			char key = evt->data.rx.buf[evt->data.rx.offset];
			if (evt->data.rx.buf[evt->data.rx.offset] == '1') {
				gpio_pin_toggle_dt(&led0);
			} else if (evt->data.rx.buf[evt->data.rx.offset] == '2') {
				gpio_pin_toggle_dt(&led0);
			} else if (evt->data.rx.buf[evt->data.rx.offset] == '3') {
				gpio_pin_toggle_dt(&led0);
			}
			
			while (k_msgq_put(&letters, &key, K_NO_WAIT) != 0) {
            	/* message queue is full: purge old data & try again */
            	k_msgq_purge(&letters);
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

void blink_thread(void)
{
	struct letter key;

	while (1) {
		 /* get a data item */
        k_msgq_get(&letters, &key, K_FOREVER);
		blink(key.key);
	}
}

K_THREAD_DEFINE(blink_thread_id, THREAD0_STACKSIZE, blink_thread, NULL, 
		NULL, NULL, THREAD0_PRIORITY, 0, 0);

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

	// Makes sure that the led is off...
	gpio_pin_set_dt(&led0, 0);

	LOG_INF("Morse code started");

    return 0;
}


