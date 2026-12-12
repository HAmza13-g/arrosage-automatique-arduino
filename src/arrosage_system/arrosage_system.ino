// Bibliotheques : communication I2C pour l'ecran et gestion du capteur DHT11.
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <DHT.h>

// Etape 1 - Definir les broches utilisees par les capteurs, le relais et les voyants.
constexpr uint8_t DHT_PIN = 2;
constexpr uint8_t SOIL_PIN = A0;
constexpr uint8_t RELAY_PIN = 8;
constexpr uint8_t RED_LED_PIN = 7;
constexpr uint8_t GREEN_LED_PIN = 6;

// Etape 2 - Definir l'etalonnage initial du capteur d'humidite du sol.
// Valeurs de depart pour le SEN0193 : calibrer selon le capteur et le sol reels.
constexpr int DRY_RAW = 520;
constexpr int WET_RAW = 260;

// Etape 3 - Definir les seuils avec hysteresis : demarrer sous 35 %, arreter a 55 %.
constexpr uint8_t START_WATERING_BELOW = 35;
constexpr uint8_t STOP_WATERING_AT = 55;

// Durees du TP : un cycle de pompage dure 10 s maximum, puis redemarrage bloque 20 s.
constexpr unsigned long MAX_PUMP_TIME = 10000UL; // 10 s
constexpr unsigned long PAUSE_TIME = 20000UL; // 20 s

// Etape 4 - Creer les objets des capteurs et de l'ecran, puis les variables d'etat.
DHT dht(DHT_PIN, DHT11);
LiquidCrystal_I2C lcd(0x27, 16, 2);

// Etats du systeme : pompe arretee / en marche / en pause.
enum PumpState { PUMP_STOPPED, PUMP_RUNNING, PUMP_PAUSED };
PumpState state = PUMP_STOPPED;
unsigned long stateStart = 0;
unsigned long lastRead = 0;
int soilPercent = 100;

// Changer d'etat et memoriser l'instant du changement.
void changeState(PumpState newState) {
  state = newState;
  stateStart = millis();
}

void setup() {
  // Etape 5 - Configurer les broches des sorties (relais et voyants).
  pinMode(RELAY_PIN, OUTPUT);
  pinMode(RED_LED_PIN, OUTPUT);
  pinMode(GREEN_LED_PIN, OUTPUT);

  // Initialiser le systeme a l'arret : le relais est actif a l'etat haut.
  digitalWrite(RELAY_PIN, LOW);
  digitalWrite(RED_LED_PIN, LOW);
  digitalWrite(GREEN_LED_PIN, HIGH);

  // Moniteur serie pour afficher humidite, pompe (ON/OFF) et etat du systeme.
  Serial.begin(9600);

  // Etape 6 - Demarrer le DHT11 et initialiser l'ecran LCD avec son retroeclairage.
  dht.begin();
  lcd.init();
  lcd.backlight();
  lcd.setCursor(0, 0);
  lcd.print("Starting...");
  delay(1500);
}

void loop() {
  // Etape 7 - Lire les capteurs toutes les deux secondes (sans bloquer les chronometres).
  const bool readNow = (lastRead == 0 || millis() - lastRead >= 2000);
  float humidity = NAN;
  float temperature = NAN;

  if (readNow) {
    lastRead = millis();

    // Etape 8 - Lire la temperature, l'humidite de l'air et la valeur brute du sol.
    humidity = dht.readHumidity();
    temperature = dht.readTemperature();
    const int raw = analogRead(SOIL_PIN);

    // Convertir la mesure du sol en pourcentage puis limiter le resultat de 0 a 100 %.
    soilPercent = map(raw, DRY_RAW, WET_RAW, 0, 100);
    soilPercent = constrain(soilPercent, 0, 100);
  }

  // Etape 9 - Machine a etats : arretee / en marche / en pause (executee a chaque tour).
  switch (state) {
    case PUMP_STOPPED:
      // Sol sec (< 35 %) : demarrer un nouveau cycle d'arrosage.
      if (soilPercent < START_WATERING_BELOW) changeState(PUMP_RUNNING);
      break;

    case PUMP_RUNNING:
      if (soilPercent >= STOP_WATERING_AT) {
        // Sol assez humide (>= 55 %) : arret normal.
        changeState(PUMP_STOPPED);
      } else if (millis() - stateStart >= MAX_PUMP_TIME) {
        // Cycle limite a 10 s : arret force puis pause.
        changeState(PUMP_PAUSED);
      }
      break;

    case PUMP_PAUSED:
      // Redemarrage interdit pendant 20 s, quelle que soit l'humidite.
      if (millis() - stateStart >= PAUSE_TIME) changeState(PUMP_STOPPED);
      break;
  }

  // Etape 10 - Commander le relais et allumer le voyant correspondant a l'etat.
  const bool watering = (state == PUMP_RUNNING);
  digitalWrite(RELAY_PIN, watering ? HIGH : LOW);
  digitalWrite(RED_LED_PIN, watering ? HIGH : LOW);
  digitalWrite(GREEN_LED_PIN, watering ? LOW : HIGH);

  // Les affichages sont mis a jour uniquement apres une nouvelle mesure.
  if (!readNow) return;

  const char* stateText = (state == PUMP_RUNNING) ? "MARCHE"
                         : (state == PUMP_PAUSED) ? "PAUSE" : "ARRET";

  // Moniteur serie : humidite (%), pompe (ON/OFF) et etat du systeme.
  Serial.print("Humidite : ");
  Serial.print(soilPercent);
  Serial.print(" % | Pompe : ");
  Serial.print(watering ? "ON" : "OFF");
  Serial.print(" | Etat : ");
  Serial.println(stateText);

  // Etape 11 - Afficher les mesures sur l'ecran ; signaler si le DHT11 n'a pas repondu.
  lcd.clear();
  if (isnan(humidity) || isnan(temperature)) {
    lcd.setCursor(0, 0);
    lcd.print("DHT11 erreur");
  } else {
    lcd.setCursor(0, 0);
    lcd.print("T:");
    lcd.print(temperature, 1);
    lcd.print("C H:");
    lcd.print(humidity, 0);
    lcd.print('%');
  }

  // Etape 12 - Afficher l'humidite du sol et l'etat actuel de la pompe.
  lcd.setCursor(0, 1);
  lcd.print("Sol:");
  lcd.print(soilPercent);
  lcd.print("% ");
  lcd.print(stateText);
}
