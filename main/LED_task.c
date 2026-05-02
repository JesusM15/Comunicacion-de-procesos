#include "LED_task.h"
#include "esp_log.h"
#include "LED_picker.h"
#include "driver/gpio.h"

const char * TAG_LED = "LED TASK"; 

static QueueHandle_t led_task_queue; 

void change_color(uint8_t color){
    switch(color){
        case 0: // rojo
            gpio_set_level((gpio_num_t) RED_GPIO, 1);
            gpio_set_level((gpio_num_t) GREEN_GPIO, 0);
            gpio_set_level((gpio_num_t) BLUE_GPIO, 0);
        break;
        case 1: // verde
            gpio_set_level((gpio_num_t) RED_GPIO, 0);
            gpio_set_level((gpio_num_t) GREEN_GPIO, 1);
            gpio_set_level((gpio_num_t) BLUE_GPIO, 0);
        break;
        case 2: // azul
            gpio_set_level((gpio_num_t) RED_GPIO, 0);
            gpio_set_level((gpio_num_t) GREEN_GPIO, 0);
            gpio_set_level((gpio_num_t) BLUE_GPIO, 1);
        break;
    }
}

void setupGPIO(){
    gpio_reset_pin((gpio_num_t) RED_GPIO);
    gpio_set_direction((gpio_num_t) RED_GPIO, GPIO_MODE_OUTPUT);

    gpio_reset_pin((gpio_num_t) GREEN_GPIO);
    gpio_set_direction((gpio_num_t) GREEN_GPIO, GPIO_MODE_OUTPUT);

    gpio_reset_pin((gpio_num_t) BLUE_GPIO);
    gpio_set_direction((gpio_num_t) BLUE_GPIO, GPIO_MODE_OUTPUT);    

}

BaseType_t led_task_send_message(led_task_msg_t msg){
    return xQueueSend(led_task_queue, &msg, portMAX_DELAY); // funcion bloqueante, bloquea la tarea hasta que se pueda enviar el mensaje.
}

static void LED_task(void * params){
    led_task_msg_t msg = {
        .msg_id = LED_TASK_MSG_START,
        .data = NULL
    };
    led_picker_start_task(); // se inicia la tarea del picker, que es la que se encarga de seleccionar el color del LED a encender.
    led_task_send_message(msg); // se manda un mensaje a simismo a traves de la cola que queremos
    while(1){
        if(xQueueReceive(led_task_queue, &msg, portMAX_DELAY)){ // funcion bloqueante, bloquea la tarea hasta que llegue un mensaje.
            switch(msg.msg_id){
                case LED_TASK_MSG_START:
                    ESP_LOGI(TAG_LED, "setting up GPIO!"); // se imprime un mensaje en la consola indicando que la tarea ha comenzado.
                    setupGPIO(); // se llama a la funcion que configura los pines del LED como salida.
                break;
                case LED_TASK_MSG_CHANGE_COLOR:
                    ESP_LOGI(TAG_LED, "changing LED color!"); // se imprime un mensaje en
                    uint8_t * n_color = msg.data;
                    change_color(*n_color);
                break;
            }
        }
    }

}

// Es la funcion que se ejecuta en el task, es la funcion que se encarga de recibir los mensajes y ejecutar las acciones correspondientes

// se manda a llamar desde main
void led_task_start(){
    ESP_LOGI(TAG_LED, "Starting LED task!"); // equivalente al printf pero con color.
    led_task_queue = xQueueCreate(10, sizeof(led_task_msg_t));  // canal de comunicacion entre LED Task y LED_Picker.
    // no es una pila, si no que se comunican mediante una cola de mensajes. El primer parametro es cantidad de mensajes que puede haber en la cola, segundo es el tamano de cada mensaje. 
    xTaskCreatePinnedToCore(&LED_task, "led_task", LED_TASK_STACK_SIZE, NULL, LED_TASK_PRIORITY, NULL, LED_TASK_CORE_ID); // comienza la tarea
}