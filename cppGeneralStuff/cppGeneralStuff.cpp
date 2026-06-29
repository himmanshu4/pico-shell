#include "pico/stdlib.h"
#include <stdio.h>
#include <string.h>
#include "pico/bootrom.h"
#include "pico/cyw43_arch.h"
#include "mfrc522.h"

/// @brief Blinks the LED on the Pico W
/// @param times Number of times to blink
/// @param delay_ms Delay in milliseconds between on and off states
void led_blink(int times, int delay_ms) {
   for (int i = 0; i < times; i++) {
      cyw43_arch_gpio_put(CYW43_WL_GPIO_LED_PIN, 1);
      sleep_ms(delay_ms);

      cyw43_arch_gpio_put(CYW43_WL_GPIO_LED_PIN, 0);
      sleep_ms(delay_ms);
   }
}
struct cmd_handler_t {
   char cmd[64];
   void (*handler)();
};
/// @brief Shell-like function to process console input and call a command handler
/// @param cmd_handler 
/// @param refresh_rate_ms 
void process_console_input(void (*cmd_handler)(char cmd[64]), int refresh_rate_ms);
void parse_cmd(char cmd[64]);

int main() {
   stdio_init_all();
   if (cyw43_arch_init()) {
      printf("Wi-Fi init failed\n");
      return -1;
   } else {
      printf("Wi-Fi init succeeded\n");
   }

   sleep_ms(2000);

   while (true) {
      process_console_input(parse_cmd, 100);
   }
}

void process_console_input(void (*cmd_handler)(char cmd[64]), int refresh_rate_ms) {
   char cmd[64];
   int idx = 0;

   printf("pico> ");
   fflush(stdout);

   idx = 0;
   cyw43_arch_gpio_put(CYW43_WL_GPIO_LED_PIN, 0);

   while (true) {
      int c = getchar_timeout_us(refresh_rate_ms * 1000); // ms to us

      if (c == PICO_ERROR_TIMEOUT) {
         continue;
      }

      if (c == '\r' || c == '\n') {
         cmd[idx] = '\0';
         break;
      }

      if (idx < sizeof(cmd) - 1) {
         putchar(c);
         led_blink(1, 50);
         cmd[idx++] = c;
      }
   }
   cyw43_arch_gpio_put(CYW43_WL_GPIO_LED_PIN, 1);

   cmd_handler(cmd);
}
void boot() {
   printf("Entering BOOTSEL...\n");
   sleep_ms(100);
   reset_usb_boot(0, 0);
}
void parse_cmd(char  cmd[64]) {
   printf("\n");
   cmd_handler_t handlers[] = {
      {"boot", boot},
      {"blink", NULL},
      {"rfid", NULL},
      {"wifi", NULL},
   };

   if (strcmp(cmd, "boot") == 0) {
      printf("Entering BOOTSEL...\n");
      sleep_ms(100);
   }
}
