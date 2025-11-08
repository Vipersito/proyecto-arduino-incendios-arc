# Sistema de Alarma Contra Incendios

**Materia:** Arquitectura de Computadoras
**Fecha:** 8 de Noviembre, 2025

---

## 1. Integrantes del Equipo

* Corado Magaña, Selvin Obed
* Espinoza Ramírez, Katherine Guadalupe
* Palacios Landaverde, Santos Isaac
* Alas Guillen, Samuel Enrique
* Cruz Perez, Moises Ernesto

---

## 2. Descripción del Proyecto

Este proyecto es un prototipo funcional de un sistema de alarma contra incendios. Utiliza un microcontrolador Arduino Uno para procesar en tiempo real las lecturas de dos sensores (DHT11 para temperatura y MQ-2 para humo/gas) y activar un sistema de alerta de 3 niveles.

---

## 3. Componentes Utilizados

* **Procesador:** Arduino Uno
* **Sensor (Temperatura):** DHT11
* **Sensor (Humo/Gas):** MQ-2
* **Salida Visual (Pantalla):** Pantalla OLED 1.3" I2C SSH1106
* **Salida Auditiva:** Buzzer (Zumbador)
* **Salida Visual (LEDs):**
    * 3 LEDs para Temperatura (Verde, Amarillo, Rojo)
    * 2 LEDs para Humo (Verde, Rojo)
* **Otros:** Protoboard, Resistencias y Cables Dupont.

---

## 4. Lógica de Alarma

El sistema opera bajo las siguientes reglas:

1.  **SEGURO:** (Temp < 30°C Y Humo < 500)
    * **Acción:** LEDs Verdes (Temp y Humo) encendidos.
2.  **ALERTA (Temperatura):** (Temp >= 30°C)
    * **Acción:** LED Amarillo (Temp) ON + Buzzer (sonido rápido).
3.  **PELIGRO (Temperatura):** (Temp >= 35°C)
    * **Acción:** LED Rojo (Temp) ON + Buzzer (sonido súper-rápido).
4.  **PELIGRO (Humo):** (Humo >= 500)
    * **Acción:** LED Rojo (Humo) ON + Buzzer (sonido súper-rápido).
5.  **CRÍTICO (Ambos):** (Temp >= 35°C Y Humo >= 500)
    * **Acción:** Ambos LEDs Rojos ON + Buzzer (sonido súper-rápido).
