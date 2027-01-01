extern void delay_sec(unsigned int);
extern void delay_ms(unsigned int);
//uart driver
extern void uart_tx(unsigned char);
extern unsigned char uart_rx(void);
extern void uart_init(unsigned int);
extern void uart_stringtx(char*ptr);
extern void uart_stringrx(char *p,unsigned int size);
extern void uart_txint(int num);
extern unsigned char uart_rx_ready(void);
