/*

*/
#include <Arduino.h>
#include "main.h"
#include "basic.h"

char buffer[BUFFER_SIZE];
uint32_t index = 0;
char input;

Console_mode console_mode = console_shell;

void clear_terminal();
void printPrompt();
void gpio_out();
void gpio_in();
int getFreeRam();

void commands(){
  char* cmd = strtok(buffer," ");
  if (cmd == NULL)
  {
    return;
  }
  
  if(strcmp(cmd,"help") == 0){
    char* task = strtok(NULL, " ");
    if (task != NULL && strcmp(task, "gpio_out") == 0){
      Serial.print(F("Way to use GPIO for output: gpio_out pin_number(2-13) pin state(0/1)"));
    }
    else if (task != NULL && strcmp(task, "gpio_in") == 0){
      Serial.print(F("Way to read the GPIO input: gpio_in pin_number(2-13)"));
    }
    else if (task != NULL && strcmp(task, "clear") == 0){
      Serial.print("-_-");
    }
    else if (task != NULL && strcmp(task, "basic") == 0){
      Serial.print("runs BASIC");
    }
    else{
      Serial.print(F("Commands: gpio_out gpio_in task3 task4 clear -- For further explanations --> help your_command "));
    } 
  }
  else if(strcmp(cmd,"gpio_in") == 0){
    gpio_in();
  }
  else if(strcmp(cmd,"gpio_out") == 0){
    gpio_out();
  }
  else if(strcmp(cmd,"clear") == 0){
    clear_terminal();
  }
    else if(strcmp(cmd,"basic") == 0){
    basic_setup();
  }
  else{
    Serial.println("Unknown command");
  }
  Serial.println();
}

void clear_terminal(){

  Serial.print(F("\x1B[2J\x1B[H"));

}

void printPrompt() {
  if(console_mode == console_shell){
    Serial.print(F("[arduino] > "));
  }
  else{
    Serial.print(F("[BASIC] > "));
  }
}


int getFreeRam() {
  extern int __heap_start, *__brkval;
  int v;
  return (int)&v - (__brkval == 0 ? (int)&__heap_start : (int)__brkval);
}

void gpio_in(){

  char* pin_str = strtok(NULL, " ");
  if (pin_str == NULL) {
    Serial.println(F("Invalid input. Usage: gpio_in <pin>"));
    return;
  }

  char* pin_end; 
  long pin = strtol(pin_str, &pin_end, 10);
  
  if (pin_end == pin_str || *pin_end != '\0' || pin < 2 || pin > 13) {
    Serial.println(F("Invalid pin number (2-13)"));
    return;
  }
  
  pinMode(pin, INPUT);
  uint8_t pin_state = digitalRead((uint8_t)pin);
  
  Serial.print(F("Pin "));
  Serial.print(pin);
  Serial.print(F(" is "));
  Serial.println(pin_state == LOW ? F("LOW") : F("HIGH"));
}

void gpio_out(){
  char* pin_str = strtok(NULL, " ");
  char* val_str = strtok(NULL, " ");

  if (pin_str == NULL || val_str == NULL) {
    Serial.println(F("Invalid input. Usage: gpio_out <pin> <0/1>"));
    return;
  }

  char* pin_end; 
  char* val_end;

  long pin = strtol(pin_str, &pin_end, 10);
  long val = strtol(val_str, &val_end, 10);
 
  if (pin_end == pin_str || *pin_end != '\0' || pin < 2 || pin > 13) {
    Serial.println(F("Invalid pin number (2-13)"));
    return;
  }
  if (val_end == val_str || *val_end != '\0' || (val != 0 && val != 1)) {
    Serial.println(F("Invalid pin state (0 or 1)"));
    return;
  }

  pinMode(pin, OUTPUT);
  digitalWrite((uint8_t)pin, (uint8_t)val);
  
  Serial.print(F("Pin "));
  Serial.print(pin);
  Serial.print(F(" is "));
  Serial.println(val == 0 ? F("LOW") : F("HIGH"));   
}

void setup() {
  Serial.begin(115200);
  Serial.println(F("Arduino Basic OS"));
  Serial.print(F("RAM: "));
  Serial.print(getFreeRam());
  Serial.println(F(" bytes available\n"));
  printPrompt();
}

void loop() {

    if (Serial.available() > 0)
    {
      input = Serial.read();
      if (input == '\r' || input == '\n')
      {
        if (index > 0)
        {
        buffer[index] = '\0';
        Serial.println();
        if(console_mode == console_shell){
          commands();
        }
        else{
          basic_process_line(buffer);
        }
        index = 0;
        Serial.println();
        printPrompt();
        }
      }
      else if (input == '\b' || input == 127)
      {
        if (index > 0)
        {
        index--;
        Serial.print("\b \b");
        }
      }
      else if (index < BUFFER_SIZE - 1)
      {
        buffer[index] = input;
        index++;    
        Serial.print(input);  
      }
      else{
        Serial.println();
        index = 0;    
        printPrompt();
      }
      
    }
    
}

