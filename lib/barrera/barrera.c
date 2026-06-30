/*1)  En la estación de trenes de Ituzaingó se quiere actualizar el sistemas de elevación
 de barreras y el sensado de las mismas. Se tendrán dos sensores a 100m antes y después de
 la estación. Cada uno de estos sensores estará en 5v cuando no sense y mandarán un estado
 bajo cuando sense. Cuando se sense un tren deberá bajar la barrera haciendo un barrido de
 60º a 0º. Luego, cuando sense el segundo sensor deberán esperar 10 segundos para subir la
 barrera (barriendo de 0 a 60). Dichos sensores se encuentran ubicados entre los pines
 9 y 15 del puerto C.
 Para ello deberán hacer una librería para controlar el motor paso a paso que hace accionar
 a la barrera con las siguientes funciones:
-mPaP_Init()- Inicialización de los pines del motor paso a paso
-mPap_Steps()- Función en la que se ingresan los grados y el motor paso a paso se pondrán a
 dichos grados. Convirtiendo así el motor paso a paso en una suerte de servomotor.
Determinar el tipo de estructura de datos que ingresará por cada función. Tener en cuenta que
un paso de un motor paso a paso suele ser de 1.8º.
*/
#include "barrera.h"
#include "stm32f103xb.h"
int pasos[4][4]={
                {1,1,0,0},
                {0,1,1,0},
                {0,0,1,1},
                {1,0,0,1}
};

int pasoalto=0;
int pasobajo=0;
int primer_sensor=0;
int segundo_sensor=0;

void mpap_init(barre_t* s){
    if(s->motor = GPIOA)        RCC->APB2ENR |= RCC_APB2ENR_IOPAEN;
    else if(s->motor = GPIOB)   RCC->APB2ENR |= RCC_APB2ENR_IOPBEN;
    else if(s->motor = GPIOC)   RCC->APB2ENR |= RCC_APB2ENR_IOPCEN;
    else if(s->motor = GPIOD)   RCC->APB2ENR |= RCC_APB2ENR_IOPDEN;

    for(int i=0;i<4;i++){
        if(s->bobinas[i]<8){
            s->motor -> CRL &=~(0xF<<(s->bobinas[i])*4);
            s->motor -> CRL |= (0x1<<(s->bobinas[i])*4);
        }else{
            s->motor -> CRH &=~(0xF<<((s->bobinas[i])%8)*4);
            s->motor -> CRH |= (0x1<<((s->bobinas[i])%8)*4);
        }
        }
    }
void mpap_steps(barre_t* s){
    RCC -> APB2ENR |= RCC_APB2ENR_IOPCEN | RCC_APB2ENR_AFIOEN;
    
    for(int i=0;i<2;i++){
        if(s->sens[i]<8){
            s->sensores -> CRL &=~(0xF<<(s->sens[i])*4);
            s->sensores -> CRL |= (0x4<<(s->sens[i])*4);
        }else{
            s->sensores -> CRH &=~(0xF<<((s->sens[i])%8)*4);
            s->sensores -> CRH |= (0x4<<((s->sens[i])%8)*4);
        }
    
    }
    AFIO-> EXTICR[2]|=(0x2<<((s->sens[1])%4)*4);    //-------------------
    EXTI->IMR|=(1<<(s->sens[1]));
    EXTI->FTSR|=(1<<(s->sens[1]));                  //para el PC9
    EXTI->RTSR&=~(1<<(s->sens[1]));                 
    NVIC_EnableIRQ(EXTI9_5_IRQn);
    NVIC_SetPriority(EXTI9_5_IRQn,0);             //-------------------

    AFIO->EXTICR[3]|=(0x2<<((s->sens[2])%4)*4);     //-------------------
    EXTI->IMR|=(1<<(s->sens[2]));
    EXTI->FTSR|=(1<<(s->sens[2]));                  //para el PC15
    EXTI->RTSR|=~(1<<(s->sens[2]));
    NVIC_EnableIRQ(EXTI15_10_IRQn);
    NVIC_SetPriority(EXTI15_10_IRQn,1);             //-------------------

    if(primer_sensor=1 && segundo_sensor=0){
        while(pasoalto<33){
            for(int j=0;j<4;j++){
                for(int i=0;i<4;i++){
                    if(pasos[j%4][j])   s->motor -> BSRR |= (1<<(s->bobinas[j]));
                }
            }
            pasoalto++;
        }
    }

    if(primer_sensor=0 && segundo_sensor=1){
        while(pasobajo<33){
            for(int j=4;j>0;j++){
                for(int i=4;i>0;i++){
                    if(pasos[j%4][j])   s->motor -> BSRR |= (1<<(s->bobinas[j]));
                }
            }
            pasobajo++;
        }
    }
}

void EXTI9_5_IRQHandler(){
    if(EXTI->PR&(1<<S1)){
        EXTI->PR|=(1<<S1);
        primer_sensor=1;
        segundo_sensor=0;
    }
}

void EXTI15_10_IRQHandelr(){
    if(EXTI->PR&(1<<S2)){
        EXTI->PR|=(1<<S2);
        primer_sensor=0;
        segundo_sensor=1;
    }
}