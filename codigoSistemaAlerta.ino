#include <U8g2lib.h>        
#include <DHT.h>            
#include <Adafruit_Sensor.h>

// ------------------------------------
// 1. DEFINICIÓN DE PINES
// ------------------------------------
#define DHTPIN 2            
#define DHTTYPE DHT11       
DHT dht(DHTPIN, DHTTYPE);
#define MQ2_A0 A0           

U8G2_SSD1306_128X64_NONAME_1_HW_I2C u8g2(U8G2_R0, /* reset=*/ U8X8_PIN_NONE); 
bool oled_funcional = true; 

#define BUZZER_PIN 7        
#define LED_TEMP_VERDE 4    
#define LED_TEMP_AMARILLO 5 
#define LED_TEMP_ROJO 6     
#define LED_HUMO_VERDE 8    
#define LED_HUMO_ROJO 13    

// ------------------------------------
// 2. CONSTANTES DE LÓGICA 
// ------------------------------------
const int HUMO_UMBRAL = 500; // Alarma de Humo >= 500
const int TEMP_ALERTA = 30;  // Alarma Amarilla >= 30°C
const int TEMP_PELIGRO = 35; // Alarma Roja >= 35°C

// ------------------------------------
// 3. DECLARACIÓN DE FUNCIONES
// ------------------------------------
void apagarActuadores();
void alarmaIntermitente(); // Alerta (Amarillo) - Rápido
void alarmaUrgente();      // Peligro (Rojo) - Súper-rápido
void mostrarEnPantalla(String estado, String detalle, float temp, int mq2_val);
void estadoSeguro(float temp, int humo);
void estadoAlertaTemp(float temp, int humo);
void estadoPeligroHumo(float temp, int humo);
void estadoPeligroTemp(float temp, int humo);
void estadoCriticoCombinado(float temp, int humo);

// ------------------------------------
// 4. IMPLEMENTACIÓN DE FUNCIONES DE ACTUADORES
// ------------------------------------

void apagarActuadores() {
  digitalWrite(BUZZER_PIN, LOW);
  digitalWrite(LED_TEMP_VERDE, LOW);
  digitalWrite(LED_TEMP_AMARILLO, LOW);
  digitalWrite(LED_TEMP_ROJO, LOW);
  digitalWrite(LED_HUMO_VERDE, LOW);
  digitalWrite(LED_HUMO_ROJO, LOW);
}

// Alerta (Amarillo) - Rápido (100ms ON, 100ms OFF)
void alarmaIntermitente() {
  if (millis() % 200 < 100) { 
    digitalWrite(BUZZER_PIN, HIGH);
  } else {
    digitalWrite(BUZZER_PIN, LOW);
  }
}

// Peligro (Rojo) - Súper-rápido (50ms ON, 50ms OFF)
void alarmaUrgente() {
  if (millis() % 100 < 50) { 
    digitalWrite(BUZZER_PIN, HIGH);
  } else {
    digitalWrite(BUZZER_PIN, LOW);
  }
}

void mostrarEnPantalla(String estado, String detalle, float temp, int mq2_val) {
  if (oled_funcional) {
    float hum = dht.readHumidity();
    if (isnan(hum)) { hum = 50.0; } 
    
    u8g2.firstPage();
    do {
      u8g2.setFont(u8g2_font_ncenR08_tr); 
      
      u8g2.drawStr(1, 12, estado.c_str()); 
      u8g2.drawStr(1, 28, detalle.c_str());
      
      String info_str = "T:" + String(temp, 1) + "C H:" + String(hum, 1) + "% MQ:" + String(mq2_val);
      u8g2.drawStr(1, 45, info_str.c_str());
      
    } while ( u8g2.nextPage() );
  }
}

// ------------------------------------
// 5. IMPLEMENTACIÓN DE FUNCIONES DE ESTADO
// ------------------------------------

// ESTADO 1: SEGURO
void estadoSeguro(float temp, int humo) {
  apagarActuadores();
  digitalWrite(LED_TEMP_VERDE, HIGH); 
  digitalWrite(LED_HUMO_VERDE, HIGH); 
  mostrarEnPantalla("SEGURO", "Temp/Humo Normal", temp, humo);
}

// ESTADO 2: ALERTA (Solo Temperatura)
void estadoAlertaTemp(float temp, int humo) {
  apagarActuadores();
  digitalWrite(LED_TEMP_AMARILLO, HIGH); 
  digitalWrite(LED_HUMO_VERDE, HIGH);    
  alarmaIntermitente(); // <-- Sonido rápido
  mostrarEnPantalla("ALERTA", "TEMP SUBIENDO", temp, humo);
}

// ESTADO 3: PELIGRO (Solo Humo)
void estadoPeligroHumo(float temp, int humo) {
  apagarActuadores();
  digitalWrite(LED_TEMP_VERDE, HIGH);  
  digitalWrite(LED_HUMO_ROJO, HIGH); 
  alarmaUrgente(); // <-- Sonido súper-rápido
  mostrarEnPantalla("PELIGRO", "HUMO DETECTADO", temp, humo);
}

// ESTADO 4: PELIGRO (Solo Temperatura)
void estadoPeligroTemp(float temp, int humo) {
  apagarActuadores();
  digitalWrite(LED_TEMP_ROJO, HIGH); 
  digitalWrite(LED_HUMO_VERDE, HIGH); 
  alarmaUrgente(); // <-- Sonido súper-rápido
  mostrarEnPantalla("PELIGRO", "TEMP MUY ALTA", temp, humo);
}

// ESTADO 5: CRÍTICO (Ambos)
void estadoCriticoCombinado(float temp, int humo) {
  apagarActuadores();
  digitalWrite(LED_TEMP_ROJO, HIGH);  
  digitalWrite(LED_HUMO_ROJO, HIGH); 
  alarmaUrgente(); // <-- Sonido súper-rápido
  mostrarEnPantalla("CRITICO!", "TEMP/HUMO ALTO", temp, humo);
}

// ------------------------------------
// 6. SETUP Y LOOP
// ------------------------------------

void setup() {
  Serial.begin(9600); 
  dht.begin();        

  delay(2000); 
  if (!u8g2.begin()) {
    oled_funcional = false;
  }
  
  // Configurar Pines de Salida
  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(LED_TEMP_VERDE, OUTPUT);
  pinMode(LED_TEMP_AMARILLO, OUTPUT);
  pinMode(LED_TEMP_ROJO, OUTPUT);
  pinMode(LED_HUMO_VERDE, OUTPUT);
  pinMode(LED_HUMO_ROJO, OUTPUT);
  
  // Prueba inicial de actuadores
  digitalWrite(LED_TEMP_VERDE, HIGH); 
  digitalWrite(LED_TEMP_AMARILLO, HIGH);
  digitalWrite(LED_TEMP_ROJO, HIGH);
  digitalWrite(LED_HUMO_VERDE, HIGH);
  digitalWrite(LED_HUMO_ROJO, HIGH); 
  digitalWrite(BUZZER_PIN, HIGH); 
  delay(500);
  apagarActuadores();
  
  Serial.println("Sistema Contra Incendios - OK!");
}

void loop() {
  // Lee más rápido (cada 200ms) para que el sonido de urgencia sea fluido
  delay(200); 

  float temperatura = dht.readTemperature(); 
  int lectura_humo = analogRead(MQ2_A0);     
  
  // --- Manejo de Falla del DHT11 ---
  if (isnan(temperatura)) { 
    temperatura = 25.0; // TEMPERATURA SIMULADA
  }
  
  bool humo_peligro = (lectura_humo >= HUMO_UMBRAL);
  
  // Lógica de Prioridades
  if (humo_peligro && (temperatura >= TEMP_PELIGRO)) {
    estadoCriticoCombinado(temperatura, lectura_humo);
  } 
  else if (temperatura >= TEMP_PELIGRO) {
    estadoPeligroTemp(temperatura, lectura_humo);
  }
  else if (humo_peligro) {
    estadoPeligroHumo(temperatura, lectura_humo);
  }
  else if (temperatura >= TEMP_ALERTA) {
    estadoAlertaTemp(temperatura, lectura_humo);
  }
  else {
    estadoSeguro(temperatura, lectura_humo);
  }
}