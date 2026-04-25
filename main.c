#include <stdio.h>
#include <time.h>
#include <stdlib.h>
#include <unistd.h>


#define SENSOR_COUNT 3
#define LOG_FILE "temperature.txt"

//Model : Holds temprerature value and threshold
typedef struct Model Model;

// View : Displays temperature data and logs it
typedef void(*ViewUpdateFunc)(float[],int);
void displayTemperature(float temperatures[], int count);
void logTemperature(float temperatures[], int count);

// Controller : Updates model and view
typedef struct Controller Controller;
void checkThreshold(Controller* controller);
void updateTempreratures(Controller * controller, float temperatures[]);

// Utility functions
float readTemperatureSensors(float temperatures[]);


void setThreshold(Model* model);

typedef struct Model{
    float temperature[SENSOR_COUNT];
    float upperthreshold;
    float lowerthreshold;
    
}Model;

typedef struct Controller{
    Model *model;
    ViewUpdateFunc update;
} Controller;


void displayTemperature(float temperatures[], int count){
    printf("Current Temperatures : \n");
    for(int i = 0; i< count; i++){
        printf("Sensor %d : %.2f\n", i+1, temperatures[i]);
    }
    printf("\n");
}


void logTemperature(float temperatures[], int count){
    FILE *fp = fopen(LOG_FILE,"a");
    if(fp == NULL){
        printf("ERROR: Could not open log file\n");
        return;
    }
    
    for(int i= 0;i<count;i++){
        fprintf(fp, "%.2f ", temperatures[i]);
    }
    printf("\n");
    fclose(fp);
}

void checkThreshold(Controller *controler){
    for(int i = 0; i < SENSOR_COUNT;i++){
        if(controler -> model -> temperature[i] > controler -> model -> upperthreshold){
            printf("Temperature Alert: Sensor %d is at %.2f degrees Celsius\n", i+1, controler -> model -> temperature[i]);
        }

        if(controler -> model -> temperature[i] < controler -> model -> lowerthreshold){
            printf("Temperature Warning: Sensor %d is at %.2f degrees Celsius\n", i+1, controler -> model -> temperature[i]);
        }
    }
}


void updateTempreratures(Controller *controller, float temperatures[]){
  //  controller -> update(temperatures, SENSOR_COUNT);
    for(int i = 0;i < SENSOR_COUNT;i++){
        controller -> model -> temperature[i] = temperatures[i];
    }

    //notify the view
    if(controller -> update){
        controller -> update(controller -> model -> temperature, SENSOR_COUNT);
    }

    // log the temperature
    logTemperature(controller -> model -> temperature, SENSOR_COUNT);

    //check threshold
    checkThreshold(controller);


    //

    
}


float readTemperatureSensors(float temperatures[]){
    for(int i = 0;i<SENSOR_COUNT;i++){
        temperatures[i] = ((float)rand() / (float)(RAND_MAX) ) * 50.0f - 10.0f;
    }


}


void setThreshold(Model* model){
    printf("Enter upper threshold : ");
    scanf("%f", &model->upperthreshold);
    printf("Enter the lower threshold : ");
    scanf("%f", &model->lowerthreshold);
}


int main(){
    // Initialize random seed
    srand(time(0));

    // Create model
    Model model;
    for(int i=0; i < SENSOR_COUNT; i++){
        model.temperature[i] = 0.0f;
    }

   // Initialize the contoller
   Controller contoller;
   contoller.model = &model;
   contoller.update = displayTemperature;

   //Set threshold
   setThreshold(&model);

   //Main loop
   printf("\nStarting temperature monitoring system...\n");
   printf("Press Ctrl+C to exit\n\n");

   int i =0;
   while(i<10){
    float temperatures[SENSOR_COUNT];
    readTemperatureSensors(temperatures);
    updateTempreratures(&contoller, temperatures);
    sleep(1);
    i++;
   }
}