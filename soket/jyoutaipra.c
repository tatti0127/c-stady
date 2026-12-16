//状態定義
typedef enum{
    STATE_IDLE,
    STATE_RECEVING,
    STATE_ERROR
} State;

//イベント定義
typedef enum{
    EVENT_FILE_START,
    EVENT_CHUNK,
    EVENT_FIEL_END,
    EVENT_TIMEOUT,
    EVENT_DISCONNECT,
    EVENT_ERROR_HANDLED
} Event;

//状態遷移
void handle_event(State *state, Event event){
    switch(*state){
        case STATE_IDLE:
            if(event == EVENT_FILE_START){
                *state == STATE_RECEVING;
            }else if(event == EVENT_CHUNK || event == EVENT_FIEL_END){
                *state == STATE_ERROR;
            }
            break;

        case STATE_RECEVING:
            if(event == EVENT_CHUNK){
                *state == STATE_RECEVING;
            }else if(event == EVENT_FIEL_END){
                *state == STATE_IDLE;
            }else if(event == EVENT_FILE_START || event == EVENT_TIMEOUT || event == EVENT_DISCONNECT){
                *state = STATE_ERROR;
            }
            break;
        case STATE_ERROR:
            if(event == EVENT_ERROR_HANDLED){

            }
            break;
    }

}