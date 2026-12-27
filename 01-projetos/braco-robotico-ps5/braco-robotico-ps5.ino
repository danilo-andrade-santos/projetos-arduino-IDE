#include <ServoEasing.hpp>

#include <Bluepad32.h>

unsigned long tempo_atual, tempo_anterior, intervalo = 50, tempo_anterior_reset, tempo_anterior_repro, intervalo_reproducao = 250; 

GamepadPtr controlePs5 = nullptr;

// Váriaveis do estado dos botões gravar e reproduzir
bool estado_atual_btn_gravar,estado_anterior_btn_gravar,estado_atual_btn_repro, estado_anterior_btn_repro, estado_atual_btn_manual,estado_anterior_btn_manual;

//modos de projetpo
bool modo_reproducao = 0,  modo_gravacao = 0;

// leituras dos botões do controle do ps5
int leitura_R1,leitura_R2,leitura_L1, leitura_L2, leitura_analogico_esquerdo_x, leitura_analogico_esquerdo_y,leitura_analogico_direito_x, leitura_analogico_direito_y;


// variaveis de controle para o código
int controle = 0, contador =0, i = 0, cont = 0, num_servo = 1, servo_repro = 1, controle_reproducao = 0, r1_l1_controle, r2_l2_controle;

//Servo utilizados
ServoEasing   servo_1,servo_2, servo_3, servo_4, servo_5, servo_6, servo_7; 


//Variaveis do servo 1
int base = 4;
int posicao_atual_servo_1 = 90;
int posicoes_servo_1[8];
int velocidade_reproducao = 40;

//Variaveis do servo 2
int Ombro_1 = 13;
int posicao_atual_servo_2  = 90;
int posicoes_servo_2[8];


//Variaveis do servo 3
int Ombro_2 = 14;
int posicao_atual_servo_3  = 90;
int posicoes_servo_3[8];

//Variaveis do servo 4
int cotovelo = 18;
int posicao_atual_servo_4  = 90;
int posicoes_servo_4[8];

//Variaveis do servo 5
int pulso_vertical = 19;
int posicao_atual_servo_5  = 90;
int posicoes_servo_5[8];

//Variaveis do servo 6
int pulso_horizontal = 23;
int posicao_atual_servo_6  = 90;
int posicoes_servo_6[8];


//Variaveis do servo 7
int garra = 25;
int posicao_atual_servo_7  = 90;
int posicoes_servo_7[8];

//variaveis da posicão anterior

 static int posicao_atual_servo_1_anti = -1;
 static int posicao_atual_servo_2_anti = -1;
 static int posicao_atual_servo_4_anti = -1;
 static int posicao_atual_servo_5_anti = -1;
 static int posicao_atual_servo_6_anti = -1;
 static int posicao_atual_servo_7_anti = -1;



void onConnectedGamepad(GamepadPtr gp) {

if (controlePs5 == nullptr){

  Serial.println("Controle conectado");
  controlePs5 = gp;
}else{

  Serial.println("Ja tem um controle conectado");
}

}

void onDisconnectedGamepad(GamepadPtr gp){

  if (controlePs5 == gp){

    Serial.println("Controle desconectado");
    controlePs5 = nullptr;
  }


}


void posicao_eixo( int leitura_analogico, int &eixo){

// Zona Morta 
if (leitura_analogico >= -25 && leitura_analogico <= 25){

       eixo+=0;
  }

// Aumenta a posição do servo
     else if (leitura_analogico > 150 && leitura_analogico <= 350){

       eixo+=1;
  }
       else if (leitura_analogico > 350 && leitura_analogico <= 535){

       eixo+=2;
  }
   
// Diminui a posição do servo
  else if (leitura_analogico > -350 && leitura_analogico <= -150){

       eixo-=1;
  }
       else if (leitura_analogico > -535 && leitura_analogico <= -350){

       eixo-=2;
  }
  

    if (eixo > 170) eixo = 170;
    if (eixo < 10)   eixo = 10;

}


void posicao_eixo_r1_l1_soma(int &somar_posicao){

      somar_posicao+=1;

      if(somar_posicao > 170){
          somar_posicao = 170;

      }
}

void posicao_eixo_r2_l2_subtrair(int &subtrair_posicao){

      subtrair_posicao -=1;

      if(subtrair_posicao < 10){
          subtrair_posicao = 10;

      }

}

void modo_manual(){
  
      // temporização para não sobrecarregar os servos
      if (tempo_atual - tempo_anterior > intervalo){
    
        //função que fará o servo da base movimentar
        posicao_eixo(leitura_analogico_esquerdo_x,posicao_atual_servo_1 );
        //função que fará os servos do ombro 1 e 2 movimentar
        posicao_eixo(leitura_analogico_esquerdo_y, posicao_atual_servo_2);

        //função que fará o servo do cotovelo  movimentar
        posicao_eixo(leitura_analogico_direito_x, posicao_atual_servo_4);

        //função que fará o servo do pulso vertical  movimentar
        posicao_eixo(leitura_analogico_direito_y, posicao_atual_servo_5);

         
          if (leitura_R1 == HIGH){
            //função que fará o servo do pulso horizontal e a garra movimentar de forma somativa
            posicao_eixo_r1_l1_soma(posicao_atual_servo_6);       
            }

            if (leitura_L1 == HIGH){
            //função que fará o servo do pulso horizontal e a garra movimentar de forma somativa
            posicao_eixo_r1_l1_soma(posicao_atual_servo_7);       
            }
        
        
         if (leitura_R2 == HIGH){
            //função que fará o servo do pulso horizontal e a garra movimentar de forma somativa
            posicao_eixo_r2_l2_subtrair(posicao_atual_servo_6);       
            }

            if (leitura_L2 == HIGH){
            //função que fará o servo do pulso horizontal e a garra movimentar de forma somativa
            posicao_eixo_r2_l2_subtrair(posicao_atual_servo_7);       
            }
    
        // Esses If's só permite movimentar se a posição atual for dirente da posição anterior
        if (posicao_atual_servo_1 != posicao_atual_servo_1_anti){
    
        servo_1.write(posicao_atual_servo_1);
        posicao_atual_servo_1_anti = posicao_atual_servo_1;
        }
      
        if (posicao_atual_servo_2 != posicao_atual_servo_2_anti){
    
        servo_2.write(posicao_atual_servo_2);
          servo_3.write(posicao_atual_servo_2);
          
        posicao_atual_servo_2_anti = posicao_atual_servo_2;
        }
  
          
        /*Serial.print("Posicao do servo 1: ");
        Serial.println(valor_POT_X);  
        Serial.println("");    
        Serial.print("Posicao do servo 2 E 3: ");
        Serial.println(valor_POT_Y);*/
        

        // Esses If's só permite movimentar se a posição atual for dirente da posição anterior
        if (posicao_atual_servo_4 != posicao_atual_servo_4_anti){
    
        servo_4.write(posicao_atual_servo_4);
        posicao_atual_servo_4_anti = posicao_atual_servo_4;
        }
      
        if (posicao_atual_servo_5 != posicao_atual_servo_5_anti){
    
        servo_5.write(posicao_atual_servo_5);
          
        posicao_atual_servo_5_anti = posicao_atual_servo_5;
        }
     
        /*Serial.print("Posicao do servo 4: ");
        Serial.println(valor_POT_X);
        Serial.println("");   
        Serial.print("Posicao do servo 5: ");
        Serial.println(valor_POT_Y);*/
       if (posicao_atual_servo_6 != posicao_atual_servo_6_anti){
    
        servo_6.write(posicao_atual_servo_6);
        posicao_atual_servo_6_anti = posicao_atual_servo_6;
        }
      
        if (posicao_atual_servo_7 != posicao_atual_servo_7_anti){
    
        servo_7.write(posicao_atual_servo_7);
          
        posicao_atual_servo_7_anti = posicao_atual_servo_7;
        }
  
        /*Serial.print("Posicao do servo 6: ");
        Serial.println(valor_POT_X);
        Serial.println("");   
        Serial.print("Posicao do servo 7: ");
        Serial.println(valor_POT_Y);*/
      
  
        tempo_anterior = tempo_atual;
      }
  }

void resetPosicoes(int servo_x[]){
  
  for(int x = 0; x < 8 ; x++){
        
          servo_x[x]= 90; 
          
        } 
  contador = 0;

}

void setup() {
  // put your setup code here, to run once:
  Serial.begin(115200);
  BP32.setup(&onConnectedGamepad, &onDisconnectedGamepad);
  BP32.forgetBluetoothKeys();

 //configuração dos servos
  //Servo 1 
  servo_1.write(90);
  servo_1.attach(base, 500, 2500);
  
  // Servo 2 
  servo_2.write(90);
  servo_2.attach(Ombro_1, 500, 2500);
  
  // Servo 3 
  servo_3.write(90);
  servo_3.attach(Ombro_2, 500, 2500);
  
  // Servo 4 
  servo_4.write(90);
  servo_4.attach(cotovelo, 500, 2500);
  
  // Servo 5 
  servo_5.write(90);
  servo_5.attach(pulso_vertical, 500, 2500);
  
  // Servo 6 
  servo_6.write(90);
  servo_6.attach(pulso_horizontal, 500, 2500);
  
  // Servo 7 
  servo_7.write(90);
  servo_7.attach(garra, 500, 2500);


}

void loop() {
 
  tempo_atual = millis();
  BP32.update();


if (controlePs5 && controlePs5->isConnected()){

//onde dever ocorrer as leituras dos botões no ps5?
estado_atual_btn_gravar = controlePs5->a();
estado_atual_btn_repro = controlePs5->b();
estado_atual_btn_manual = controlePs5->y();
leitura_R1 = controlePs5->r1();
leitura_R2 = controlePs5->r2();
leitura_L1 = controlePs5->l1();
leitura_L2 = controlePs5->l2();
leitura_analogico_esquerdo_x = controlePs5->axisX();
leitura_analogico_esquerdo_y = controlePs5->axisY();
leitura_analogico_direito_x = controlePs5->axisRX();
leitura_analogico_direito_y = controlePs5->axisRY();

}


//Botão para voltar ao modo manual
    if (estado_atual_btn_manual != estado_anterior_btn_manual){
     
          delay(50);
      if(controlePs5->y()){
      
        if(modo_reproducao || modo_gravacao){
    
          modo_reproducao = 0;
          modo_gravacao = 0;
          Serial.print("Modo manual... ");
        
        }
      
      
      }
        estado_anterior_btn_manual = estado_atual_btn_manual;
    }
   







//Botão para reproduzir as posições gravadas
    if (estado_atual_btn_repro != estado_anterior_btn_repro){
     
          delay(50);
      if(controlePs5->b()){
      
        if(!modo_reproducao && contador > 0){
    
          modo_reproducao = 1;
          modo_gravacao = 0;
          controle_reproducao = 0;
          i = 0;
          Serial.print("Modo de reproducao... ");
        
        }
      
      
      }
        estado_anterior_btn_repro = estado_atual_btn_repro;
    }
   





// botão para gravar a posição
    if (estado_atual_btn_gravar != estado_anterior_btn_gravar) {
        delay(50);

      if(controlePs5->a()){


         if(!modo_gravacao){
      
            modo_reproducao = 0;
            modo_gravacao = 1;
            resetPosicoes(posicoes_servo_1);
            resetPosicoes(posicoes_servo_2);
            resetPosicoes(posicoes_servo_3);
            resetPosicoes(posicoes_servo_4);
            resetPosicoes(posicoes_servo_5);
            resetPosicoes(posicoes_servo_6);
            resetPosicoes(posicoes_servo_7);
            contador = 0;
            i = 0;
            Serial.println("Modo de Gravacao... ");
        
     
          }
          
          // limite de gravações de posições
          else if ( contador >= 8){
        
            Serial.println("Quantidade maxima atingida");
      
          } // permite gravar uma quantide de posições para os servos
     
      
          else if ( modo_gravacao && contador < 8){ 
            
            // grava as posições dos servos em cada posição
            // a ordem segue controlada pelo "contador" (contador = 0 = 1ª posição)
              posicoes_servo_1[contador] = posicao_atual_servo_1;
              posicoes_servo_2[contador] = posicao_atual_servo_2;
              posicoes_servo_3[contador] = posicao_atual_servo_2;
              posicoes_servo_4[contador] = posicao_atual_servo_4;
              posicoes_servo_5[contador] = posicao_atual_servo_5;
              posicoes_servo_6[contador] = posicao_atual_servo_6;
              posicoes_servo_7[contador] = posicao_atual_servo_7;
              Serial.print("Posicoes ");
              Serial.print(contador);
              Serial.println(" Gravadas"); 
             contador +=1;
           
          }

      }

      estado_anterior_btn_gravar = estado_atual_btn_gravar;

    }

    // Modo manual -> aqui eu chamo a função manual
  
    if (!modo_gravacao && !modo_reproducao){
        modo_manual();
    } 


     // Modo gravação -> aqui eu chamo novamente a função manual
    // Isso com o intuito de posicionar os servos e gravar as suas posições

    else if (modo_gravacao && !modo_reproducao){
     
        modo_manual();
    
      }





       // Modo reprodução -> aqui é onde ocorre a reprodução das posições gravas
   // ocorrem sempre da base (1ª movimento) á garra (ultimo movimento)

   else if (!modo_gravacao && modo_reproducao){
     
     switch (controle_reproducao){
        
          case 0:


            if (posicao_atual_servo_1 != posicoes_servo_1[i]) {
            // .write(posição, velocidade)
            servo_1.startEaseTo(posicoes_servo_1[i], velocidade_reproducao);
            
            // Atualiza a variável para não ficar reenviando o comando em loop
            posicao_atual_servo_1 = posicoes_servo_1[i]; 
        }
         
        //coloca o servo da base na sua primeira posição, sendo orienta pelo "i" (igual o contador)
        // espera 2 segundos para poder realizar o proximo movimento
        delay(200);
        if (!servo_1.isMoving()) {

              controle_reproducao = 1;
          
            
        }
          break;
       
          case 1:

      // Movimento combinado dos Ombros (Servos 2 e 3)
        if (posicao_atual_servo_2 != posicoes_servo_2[i]) {
            servo_2.startEaseTo(posicoes_servo_2[i], velocidade_reproducao);
            servo_3.startEaseTo(posicoes_servo_2[i], velocidade_reproducao); // Usa a mesma posição do servo 2
            posicao_atual_servo_2 = posicoes_servo_2[i];
        }
        
          delay(200);
        // SÓ avança se AMBOS os servos (2 e 3) pararem de se mover
        if (!servo_2.isMoving() && !servo_3.isMoving()) {
             
       
              controle_reproducao = 2;
              
       
          
        } 
      
          break;
       
          case 2:

          // Servo 4 (Cotovelo)
        if (posicao_atual_servo_4 != posicoes_servo_4[i]) {
            servo_4.startEaseTo(posicoes_servo_4[i], velocidade_reproducao);
            posicao_atual_servo_4 = posicoes_servo_4[i];
        }
       delay(200);
        if (!servo_4.isMoving() ){
            
              controle_reproducao = 3;
              
       
          
        } 
          break;

          case 3:

          // Servo 4 (pulso_verticalelo)
        if (posicao_atual_servo_5 != posicoes_servo_5[i]) {
            servo_5.startEaseTo(posicoes_servo_5[i], velocidade_reproducao);
            posicao_atual_servo_5 = posicoes_servo_5[i];
        }
       delay(200);
        if (!servo_5.isMoving()) {
            
       
              controle_reproducao = 4;
              
       
            
        } 
          break;
 
          case 4:

          // Servo 6 (pulso_horizontal)
        if (posicao_atual_servo_6 != posicoes_servo_6[i]) {
            servo_6.startEaseTo(posicoes_servo_6[i], velocidade_reproducao);
            posicao_atual_servo_6 = posicoes_servo_6[i];
          }
          delay(200);
        if (!servo_6.isMoving()) {
      
              controle_reproducao = 5;
              
       
            
        } 
          
          break;

          case 5:

         // Servo 7 (garra)
        if (posicao_atual_servo_7 != posicoes_servo_7[i]) {
            servo_7.startEaseTo(posicoes_servo_7[i], velocidade_reproducao);
            posicao_atual_servo_7 = posicoes_servo_7[i];
        }
        delay(200);
        if (!servo_7.isMoving() ) {
            
       
              controle_reproducao = 6;
             
       
            
        } 
          
        break;
  
       //zera o "controle_reproducao" para passar novamente por cada servo e o "i" para as outras posições e reproduzir as outras sequências
        case 6:
             
             delay(200);
              controle_reproducao = 0;
              i+=1;
              
            
            
            
       if (i >= contador){
          Serial.println("Sequencia finalizada");
          i =0;
          
       
       }
          
          break;
     
     }
      
    }
    

}
