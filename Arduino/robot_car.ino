//Capteur ultrason HC-SR04
#define TRIG_PIN 7 //Broche qui envoie le signal
#define ECHO_PIN 8 //Broche qui reçois le signal


//  Moteur l298n
//coté gauche
#define ENA 3 //vitesse du coté gauche
#define IN1 5
#define IN2 6

//coté droit
#define ENB 11 //vitesse du coté droit
#define IN3 9 
#define IN4 10

//ROBOT
#define STOP_THRESHOLD 15 //Objet à moins de 15cm = stop
#define SLOW_THRESHOLD 30 //Ralentissement objet à 30cm

#define FULL_SPEED 180 //Vitesse max 
#define SLOW_SPEED 100 //Vitesse réduite




void setup() {
  // put your setup code here, to run once:
  Serial.begin (9600);

  //Capteur ULTRASON allumage
  pinmode(TRIG_PIN, OUTPUT);
  pinmode(ECHO_PIN, INPUT);

  //Broche pour moteur
  pinmode();
  pinmode();
  
  
}

void loop() {
  // put your main code here, to run repeatedly:
  measurDistance()
    if distance 
}
