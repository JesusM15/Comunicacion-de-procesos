#ifndef LED_TASK_H
#define LED_TASK_H

// esto se le llama guardas son includes de diferentes librerias
// esto asegura que se incluya UNA sola vez el contenido del archivo de cabecera
// si no se usan guardas, el compilar puede decir que hay una redefinicion de funciones o variables, lo que genera errores de compilacion

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#define RED_GPIO 6
#define GREEN_GPIO 5
#define BLUE_GPIO 4

// definir las variables, el core en el que esta
// definimos el PCB de este task
#define LED_TASK_STACK_SIZE 4096
#define LED_TASK_PRIORITY 1
#define LED_TASK_CORE_ID 1

typedef enum {
    LED_TASK_MSG_START = 0,
    LED_TASK_MSG_CHANGE_COLOR
} led_task_message_enum;

typedef struct led_task_message {
    led_task_message_enum msg_id;
    void * data;
} led_task_msg_t;

BaseType_t led_task_send_message(led_task_msg_t msg);

void led_task_start();

#endif /* LED_TASK_H */