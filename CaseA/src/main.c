#include "uart.h"

static void send_status(void)
{
  if (PORTB & (1 << PB0))
    uart_send_text("LED=ON\r\n");
  else
    uart_send_text("LED=OFF\r\n");
}

int main(void)
{
  DDRB |= (1 << PB0);   // Uno D8: active-high LED.
  PORTB &= ~(1 << PB0); // Start OFF.
  uart_init();
  uart_send_text("READY\r\n");

  while (1)
  {
    unsigned char command = uart_receive();
    if (command == '1')
    {
      PORTB |= (1 << PB0);
      send_status();
    }
    else if (command == '0')
    {
      PORTB &= ~(1 << PB0);
      send_status();
    }
    else if (command == '?')
    {
      send_status();
    }
    else if (command != '\r' && command != '\n')
    {
      uart_send_text("ERR\r\n");
    }
  }
}
