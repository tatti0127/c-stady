//step1-レジスタ定義-仮想UART

volatile uint32_t UART_STATUS;
volatile uint32_t UART_DATA;
volatile uint32_t UART_CTRL;

#define UART_RX_READY (1 << 0)
#define UART_TX_RESDY (1 << 1)

//stap2-初期赤関数-UARTを使える状態にする関数(UART_Init)

void UART_Init(void){
    UART_CTRL = 0;
    UART_STATUS = UART_TX_READY; // 最初は送信可能
}

//step3-送信関数

void UART_SendByte(uint8_t c){
    while(!(UART_STATUS & UART_TX_READY)){//送信可能状態か
        //送信可能になるまで待つ
    }
    UART_DATA = c;
    UART_STATUS &= ~UART_TX_READY;
}

//step4-受信バッファ

#define RX_BUF_SIZE 256

volatile uint8_t rx_buf[RX_BUF_SIZE];
volatile int rx_head = 0;
volatile int rx_tail = 0;

//step5-受信割込み(ISR)

void UART_RX_ISR(void){
    uint8_t c = (uint8_t)UART_DATA;

    int next = (rx_head + 1) % RX_BUF_SIZE;
    if(next != rx_tail){
        rx_buf[rx_head] = c;
        rx_head = next;
    }

    UART_STATUS &= ~UART_RX_READY;
}

//step6-メイン側で読む関数

int UART_ReadByte(uint8_t *out){
    if(rx_head == rx_tail){
        return 0;
    }

    *out = rx_buf[rx_tail];
    rx_tail = (rx_tail + 1) % RX_BUF_SIZE;
    return 1;
}

//step7-ステートマシンとの結合

typedef enum{
    CMD_IDLE,
    CMD_RECEIVING,
    CMD_COMPLETE
} CmdState;

CmdState cmd_state = CMD_IDLE;
uint8_t cmd_buf[32];
int cmd_pos = 0;

void ProcessUART(void){
    uint8_t c;

    switch(cmd_state){
    
    case CMD_IDLE:
        if(UART_ReadByte(&c)){
            cmd_pos = 0;
            cmd_buf[cmd_pos++] = c;
            cmd_state = CMD_RECEIVING;
        }
        break;
    case CMD_RECEIVING:
        if(UART_ReadByte(&c)){
            if(c == '\n'){
                cmd_state = CMD_COMPLETE;
            }else{
                cmd_buf[cmd_pos++] = c;
            }
        }
        break;
    case CMD_COMPLETE:
        cmd_state = CMD_IDLE;
        break;
    }
}