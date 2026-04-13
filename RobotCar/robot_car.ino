//  Capteur ultrason HC-SR04
#define TRIG_PIN 7 //Broche qui envoie le signal
#define ECHO_PIN 8 //Broche qui reçois le signal


//  Moteur l298n
//coté gauche
#define ENA 3 //Vitesse du côté gauche
#define IN1 5
#define IN2 6
  
//coté droit
#define ENB 11 //Vitesse du côté droit
#define IN3 9 
#define IN4 10

//ROBOT
#define STOP_THRESHOLD 15 //Objet à moins de 15cm = stop
#define SLOW_THRESHOLD 30 //Ralentissement objet à 30cm

#define FULL_SPEED 180 //Vitesse max 
#define SLOW_SPEED 100 //Vitesse réduite

#define BACKUP_TIME 300 //Combien de temps le robot recul 0.3s
#define TURN_TIME 400  //Combien de temps le robot tourne 0.4s

//  Fonction pour bouger le robot
//Pour avancer
void  moveForward(int, speed) {
  analogWrite(ENA, speed) //Vitesse moteur coté gauche
  analogWrite(ENB, speed) //Vitesse moteur coté droit

 //Moteur gauche en avant
  digitalWrite(IN1, HIGH)
  digitalWrite(IN2, LOW)

 //Moteur droit en avant
  digitalWrite(IN3, HIGH)
  digitalWrite(IN4, LOW)
}
