#include "wifi_helper.h"
#include <WiFi.h> // Necesario para usar el objeto WiFi

// IMPORTANTE: Debes envolver todo en el mismo namespace que declaraste en el .h
namespace wifi_helper {

    /**
     * @brief Escanea las redes WiFi disponibles.
     * @return Un vector de Strings con los SSIDs de las redes encontradas.
     */
    std::vector<String> scanNetworks() {
        std::vector<String> networks; // Vector para guardar los nombres

        Serial.println("Iniciando escaneo de redes...");
        
        // Configura el modo WiFi a Estación (para escanear)
        WiFi.mode(WIFI_STA);
        WiFi.disconnect(); // Desconecta de cualquier red anterior
        delay(100);

        // Inicia el escaneo y obtiene el número de redes encontradas
        int n = WiFi.scanNetworks();

        if (n == 0) {
            Serial.println("No se encontraron redes.");
        } else {
            Serial.print(n);
            Serial.println(" redes encontradas:");
            
            // Guarda cada SSID en el vector
            for (int i = 0; i < n; ++i) {
                networks.push_back(WiFi.SSID(i));
            }
        }
        
        // Limpia los resultados del escaneo de la memoria del ESP32
        WiFi.scanDelete(); 

        return networks; // Devuelve el vector
    }

    /**
     * @brief Se conecta a una red WiFi específica.
     * @param ssid El nombre (SSID) de la red.
     * @param password La contraseña de la red.
     * @param timeoutMs Tiempo de espera en milisegundos.
     * @return true si la conexión fue exitosa, false si falló o hubo timeout.
     */
    bool connectToWiFi(const char* ssid, const char* password, unsigned long timeoutMs) {
        WiFi.begin(ssid, password);
        unsigned long start = millis();

        // Espera a que se conecte o se cumpla el timeout
        while (WiFi.status() != WL_CONNECTED) {
            if (millis() - start > timeoutMs) {
                Serial.println("Timeout de conexión.");
                return false;
            }
            delay(500);
            Serial.print(".");
        }

        Serial.println("\nWiFi conectado!");
        Serial.print("IP: ");
        Serial.println(WiFi.localIP());
        return true;
    }

    /**
     * @brief Verifica si el WiFi está actualmente conectado.
     * @return true si está conectado, false si no.
     */
    bool isWiFiConnected() {
        return (WiFi.status() == WL_CONNECTED);
    }

} // Fin del namespace wifi_helper