#include <SPI.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SH110X.h>

// Dirección I2C de la pantalla OLED
#define i2c_Address 0x3C // Dirección típica para pantallas OLED

// Definir el tamaño de la pantalla
#define SCREEN_WIDTH 128 // Ancho de la pantalla OLED en píxeles
#define SCREEN_HEIGHT 64 // Alto de la pantalla OLED en píxeles
#define OLED_RESET -1    // No es necesario un pin de reset para este modelo

// Inicializar la pantalla OLED con la librería Adafruit_SH110X
Adafruit_SH1106G display = Adafruit_SH1106G(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

// Definir el pin al que está conectado el sensor LM35
const int pinLM35 = A0;             // Pin analógico donde está conectado LM35 Vout
const unsigned long intervalo = 1000; // Intervalo de actualización en ms
unsigned long ultimaMillis = 0;

void setup() {
  Serial.begin(9600);  // Inicializar comunicación serial
  
  // Iniciar pantalla OLED
  delay(250); // Esperar a que la pantalla se encienda
  display.begin(i2c_Address, true); // Dirección 0x3C por defecto
  display.setContrast(255);  // Ajustar el contraste de la pantalla

  // Limpiar la pantalla antes de comenzar
  display.clearDisplay();
  display.display();
}

void loop() {
  unsigned long ahora = millis();
  
  // Actualizar cada cierto intervalo
  if (ahora - ultimaMillis >= intervalo) {
    ultimaMillis = ahora;

    // Leer el valor del sensor LM35
    int lectura = analogRead(pinLM35);              // Lectura del sensor (0..1023)
    const float Vref = 5.0;                         // Ajustar si tu referencia ADC es distinta
    float voltaje = lectura * (Vref / 1023.0);      // Convertir a voltaje
    float tempC = voltaje * 100.0;                  // LM35: 10 mV/°C -> Factor 100

    // Limpiar la pantalla antes de mostrar nuevos datos
    display.clearDisplay();

    // Mostrar la temperatura en la pantalla OLED
    display.setTextSize(1);                // Tamaño de texto 1
    display.setTextColor(SH110X_WHITE);    // Color del texto en blanco
    display.setCursor(0, 0);               // Establecer la posición del cursor
    display.print("Temp: ");               
    display.print(tempC, 2);               // Imprimir la temperatura con 2 decimales
    display.println(" C");                 // Agregar la unidad

    // Actualizar la pantalla
    display.display();
  }

  // Puedes hacer otras tareas no bloqueantes aquí
}
