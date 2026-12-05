#include <Arduino.h>
#include "main.h"
#include "basic.h"

constexpr uint8_t BASIC_MAX_LINES = 10;
constexpr uint8_t BASIC_LINE_SIZE = 40;

struct basic_line
{
    uint16_t line_num;
    char text[BASIC_LINE_SIZE];  
};

basic_line basic_line_prog[BASIC_MAX_LINES];

uint8_t line_count = 0;

void basic_print(char* argument);
void basic_print_num(char* num_argument);
void basic_config_gpio(char* argument);
void basic_write_gpio(char* argument);
void basic_read_gpio(char* argument);
void basic_store_list(long line_num, char* argument);
void basic_run();
bool basic_delay(char* argument);
bool basic_kill_process();
int8_t basic_goto(char* argument);

void basic_setup(){
    Serial.println();
    Serial.println(F("BASIC"));
    Serial.print(F("RAM: "));
    Serial.print(getFreeRam());
    Serial.println(F(" bytes available\n"));
    console_mode = console_basic;
}

void basic_process_line(char* line){

    while (*line == ' ')
    {
        line++;
    }
    if (*line == '\0')
    {
        return;
    }
    
    char* command = line; //Start of command
    char* argument = NULL;

    char* start_line = command;
    char* end_line;
    long line_num = strtol(start_line,&end_line,10);

    if (start_line != end_line) // Checks if it starts with number
    {
        basic_store_list(line_num, end_line);
        return;
    }
    
    while (*line != ' ' && *line != '\0')
    {
        line++;
    }
    
    if (*line == ' ')
    {
        *line = '\0'; // Command = PRINT\0
        line++;

        while (*line == ' ')
        {
            line++;
        }
        if (*line != '\0')
        {
            argument = line; //Start of the Argument
        }
        
    }

    
    if (strcmp(command, "EXIT") == 0){
        console_mode = console_shell;
        return;
    }
    else if(strcmp(command, "CLEAR") == 0){
        clear_terminal();
        return;
    }
    else if(strcmp(command, "LIST") == 0){
        for (uint8_t i = 0; i < line_count; i++){
            Serial.print(basic_line_prog[i].line_num);
            Serial.print(' ');
            Serial.println(basic_line_prog[i].text);      
        }
        return;
    }
    else if(strcmp(command, "PRINT") == 0){
        basic_print(argument);
        return;
    }
    else if(strcmp(command, "GPIO_CONF") == 0){
        basic_config_gpio(argument);
        return;
    }
    else if(strcmp(command, "GPIO_WRITE") == 0){
        basic_write_gpio(argument);
        return;
    }
    else if(strcmp(command, "GPIO_READ") == 0){
        basic_read_gpio(argument);
        return;
    }
    else if(strcmp(command, "RUN") == 0){
        basic_run();
        return;
    }
    else if (strcmp(command, "DELAY") == 0)
    {
        basic_delay(argument);
    }
    
    else{
        Serial.println(F("Unknown Command"));
        return;
    }

}

void basic_print(char* argument){
    if (argument == NULL) {
            Serial.println(F("Please enter an argument"));
            return;
        }
        else if (*argument >= '0' && *argument <= '9') {
            basic_print_num(argument);
            return;
        }
        else if (*argument != '"') {
            Serial.println(F("Argument should start with a quote"));
            return;
        }
        
        char* text = argument + 1;
        char* closing_quote = strchr(text, '"');
        
        if (closing_quote == NULL){
            Serial.println(F("Argument should end with a quote"));
            return;
        }
        
        char* remaining = closing_quote + 1;
        
        while (*remaining == ' ') {
            remaining++;
        }
        if (*remaining != '\0') {
            Serial.println(F("Unexpected characters after quote"));
            return;
        }
        *closing_quote = '\0';
        
        Serial.println(text);
        return;
}



void basic_print_num(char* num_argument){

    char* cursor;

    long num1 = strtol(num_argument,&cursor,10);

    if (cursor == num_argument)
    {
        Serial.println(F("Invalid first number"));
        return;
    }
    if (*cursor == '\0'){
    Serial.println(num1);
    return;
    }
    while (*cursor == ' ')
    {
        cursor++;
    }

    // Cursor on the operator

    char op = *cursor; 

    if (op != '+' && op != '-' && op != '*' && op != '/'){
        Serial.println(F("Invalid operator"));
        return;
    }
    
    cursor++;

    while (*cursor == ' ') {
        cursor++;
    }
    // Cursor on the second number

    char* num2_end;

    long num2 = strtol(cursor,&num2_end,10);

    if (cursor == num2_end) {
        Serial.println(F("Invalid second number"));
        return;
    }
    while (*num2_end == ' ') {
        num2_end++;
    }
    if (*num2_end != '\0'){
        Serial.println(F("Unexpected Characters"));
        return;
    }

    if (op == '+'){
        num1 += num2;
    }
    else if (op == '-'){
        num1 -= num2;
    }
    else if (op == '*'){
        num1 *= num2;
    }        
    else if(op == '/' && num2 == 0){
        Serial.println(F("Division by 0!"));
        return;
    }
    else if (op == '/'){
        num1 /= num2;
    }

    Serial.println(num1);
    return;
}

void basic_store_list(long line_num, char* end_line){

    if (*end_line != ' ' && *end_line != '\0'){
        Serial.println(F("Invalid line number"));
    return;
    }
    if (line_num < 1 || line_num > 65535){
        Serial.println(F("Invalid line number"));
        return;
    }
    
    size_t text_length = strlen(end_line);

    while (*end_line == ' '){
        end_line++;
    }
    if (*end_line == '\0'){
    Serial.println(F("Program line is empty"));
    return;
    }
    if (text_length >= BASIC_LINE_SIZE){
        Serial.println(F("Program line is too long"));
        return;
    }
    
    char* command = end_line;

    uint8_t position = 0;

    while (position < line_count && basic_line_prog[position].line_num < line_num){
        position++;
    }
    if (position < line_count && basic_line_prog[position].line_num == line_num){
        strcpy(basic_line_prog[position].text, command);
        return;
    }
    if (line_count >= BASIC_MAX_LINES){
        Serial.println(F("Memory Full"));
        return;
    }
    
    for (uint8_t i = line_count; i > position; i--){
        basic_line_prog[i] = basic_line_prog[i-1];
        
    }
    
    basic_line_prog[position].line_num = (uint16_t)line_num;
    strcpy(basic_line_prog[position].text,command);

    line_count++;
    
    return;
}

int8_t basic_goto(char* argument){

    if (argument == NULL){
        Serial.println(F("GOTO requires a line number"));
        return -1;
    }

    char* start_arg = argument;
    char* end_arg;
    long aimed_line = strtol(start_arg,&end_arg,10);
    
    if (*end_arg != ' ' && *end_arg != '\0'){
        Serial.println(F("Invalid line number"));
        return -1;
    }
    if (*end_arg != '\0' || aimed_line < 1 || aimed_line > 65535){
        Serial.println(F("Invalid line number"));
        return -1;
    }
    for (uint8_t i = 0; i < line_count; i++){
        if (aimed_line == basic_line_prog[i].line_num){
            return i;
        }
    }
    
    Serial.println(F("Line number does not exist"));
    return -1;
}

void basic_config_gpio(char* argument){
     
   if (argument == NULL){
            Serial.println(F("Usage: GPIO_CONF PIN[2/13] OUTPUT/INPUT "));
            return;
        }   

    while (*argument == ' ')
    {
        argument++;
    }
    
    char* cursor;
    char* pin_conf;
    char* pin_end;
    long pin_num = strtol(argument,&pin_end,10);

    if (pin_num < 2 || pin_num > 13){
         Serial.println(F("Invalid pin number"));
        return;
    }
    if (*pin_end != ' ' && *pin_end != '\0'){
         Serial.println(F("Invalid pin number"));
         return;
    }
    
    cursor = pin_end;
    while(*cursor == ' '){
        cursor++;    
    }

    if (*cursor == '\0'){
    Serial.println(F("Missing pin config"));
    return;
    }

    pin_conf = cursor;

    while (*cursor != ' ' && *cursor != '\0'){
        cursor++;
    }
    if (*cursor != '\0'){
        Serial.println(F("Unexpected characters after pin config"));
        return;
    }

    *cursor = '\0'; // OUTPUT\0
    cursor++;      
    
    while(*cursor == ' ' ){
        cursor++;    
    }
    if (*cursor != '\0')
    {
    Serial.println(F("Invalid pin config"));
    return;
    }
      
    if (strcmp(pin_conf, "OUTPUT") == 0){
        pinMode((uint8_t)pin_num, OUTPUT);

    }
    else if (strcmp(pin_conf, "INPUT") == 0){
        
        pinMode((uint8_t)pin_num, INPUT);
        
        Serial.print(F("GPIO state: "));
        Serial.println(digitalRead((uint8_t)pin_num));
    }
    else
    {
        Serial.println(F("Invalid pin config"));
        return;
    }
    return;
}

void basic_write_gpio(char* argument){
    
    if (argument == NULL){
            Serial.println(F("Usage: GPIO_WRITE PIN[2/13] [1/0]"));
            return;
        }   

    while (*argument == ' ')
    {
        argument++;
    }
    
    char* cursor;
    char* pin_end;
    long pin_num = strtol(argument,&pin_end,10);

    if (pin_num < 2 || pin_num > 13){
         Serial.println(F("Invalid pin number"));
        return;
    }
    if (*pin_end != ' ' && *pin_end != '\0'){
         Serial.println(F("Invalid pin number"));
         return;
    }
    
    cursor = pin_end;
    char* state_start = cursor;
    char* pin_state_end;

    long pin_state = strtol(state_start, &pin_state_end, 10);

    if (pin_state_end == state_start) {
        Serial.println(F("Invalid pin state"));
        return;
    }

    while (*pin_state_end == ' '){
        pin_state_end++;
    }

    if (*pin_state_end != '\0' || (pin_state != 0 && pin_state != 1)){
        Serial.println(F("Invalid pin state"));
        return;
    }
    
    
    if (pin_state == 1){
        digitalWrite((uint8_t)pin_num, HIGH);
    }
    else{
        digitalWrite((uint8_t)pin_num, LOW);
    }
    
    return;

}

void basic_read_gpio(char* argument){
     if (argument == NULL){
            Serial.println(F("Usage: GPIO_READ [PIN 2/13]"));
            return;
        }   

    while (*argument == ' ')
    {
        argument++;
    }
    
    char* cursor;
    
    char* pin_end;
    long pin_num = strtol(argument,&pin_end,10);

    if (pin_num < 2 || pin_num > 13){
         Serial.println(F("Invalid pin number"));
        return;
    }
    if (*pin_end != ' ' && *pin_end != '\0'){
         Serial.println(F("Invalid pin number"));
         return;
    }
    
    cursor = pin_end;
    while(*cursor == ' '){
        cursor++;    
    }

    if (*cursor != '\0'){
    Serial.println(F("Unexpected characters after pin number"));
    return;
    }

    Serial.print(F("GPIO state: "));
    Serial.println(digitalRead((uint8_t)pin_num));
    
    return;
}

void basic_run(){

    char* command;
    char* argument;
    char* cursor;
    char buffer_temp[BASIC_LINE_SIZE];

    uint8_t index = 0;

    while (index < line_count){

        if (basic_kill_process() == true){    

            return;
        }
        
        strcpy(buffer_temp,basic_line_prog[index].text);

        argument = NULL;
        command = buffer_temp;
        cursor = command;
        
        while (*cursor != ' ' && *cursor != '\0'){
            cursor++;
        }
        if (*cursor == ' '){
            *cursor = '\0'; // command = smth\0
            cursor++;
            while (*cursor == ' '){
                cursor++;
            }
            if (*cursor != '\0'){
                argument = cursor;
            }   
        }
        if(strcmp(command,"PRINT") == 0){
            basic_print(argument);
            index++;
        }
        else if(strcmp(command,"GOTO") == 0){
            int8_t target_index = basic_goto(argument);
            if (target_index < 0){
                return;
            }
            index = (uint8_t)target_index;
            
        }
        else if(strcmp(command,"GPIO_CONF") == 0){
            basic_config_gpio(argument);
            index++;
        }
        else if(strcmp(command,"GPIO_WRITE") == 0){
            basic_write_gpio(argument);
            index++;
        }
        else if(strcmp(command,"GPIO_READ") == 0){
            basic_read_gpio(argument);
            index++;
        }
        else if(strcmp(command,"DELAY") == 0){
            bool it = basic_delay(argument);
            if (it == true){
                index++;
            }
            else{
                return;
            }
            
        }
        else{
            Serial.println(F("Invalid command"));
            return; 
        }
    }
}

bool basic_delay(char* argument){

    if (argument == NULL){
        Serial.println(F("DELAY requires a duration"));
        return false;
    }
    while (*argument == ' '){
        argument++;
    }
   
    char* delay_end;
    long delay_time = strtol(argument, &delay_end, 10);
    if (delay_end == argument) {
        Serial.println(F("Invalid delay"));
        return false;
    }
    while (*delay_end == ' '){
        delay_end++;
    }
    if (*delay_end != '\0' || delay_time < 0) {
        Serial.println(F("Invalid delay"));
        return false;
    }

    unsigned long prev_time = millis();
    
    while (millis() - prev_time < (unsigned long)delay_time){
       
        if(basic_kill_process()){

            return false;
        }
    }
    
    return true;
    
}

bool basic_kill_process(){

    if (Serial.available() > 0){

        char buf = Serial.read();

        if (buf == 0x3){
            return true;
        }
        
    }
    return false;
    
}