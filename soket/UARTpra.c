typedef enum{
    STATE_IDLE,
    STATE_RECEVING,
    STATE_ERROR
} State;

typedef enum{
    EVENT_FILE_START,
    EVENT_CHUNK,
    EVENT_FIEL_END,
    EVENT_TIMEOUT,
    EVENT_DISCONNECT,
    EVENT_ERROR_HANDLED
} Event;

void handle_event(State *state, Event event){
    switch(*state){
        case STATE_IDLE:
            if(event == EVENT_FILE_START){
                *state = STATE_RECEVING;
            }else if(event == EVENT_CHUNK || event == EVENT_FIEL_END){
                *state = STATE_ERROR;
            }
            break;
        case STATE_RECEVING:
            if(event == EVENT_CHUNK){

            }else if(event == EVENT_FIEL_END){
                *state = STATE_IDLE;
            }else if(event == EVENT_FILE_START || event == EVENT_DISCONNECT || event == EVENT_TIMEOUT){
                *state = STATE_ERROR;
            }
            break;
        case STATE_ERROR:
            if(event == EVENT_ERROR_HANDLED){
                *state = STATE_IDLE;
            }
            break;
    }
}