
unsigned int echoTicks = 0;
unsigned int distance = 0;

void setup()
{
    pinMode(2, OUTPUT);
    pinMode(3, INPUT);

    Serial.begin(9600);

    TCCR1A = 0;
    TCCR1B = 0;

    OCR1A = 19;
}

void loop()
{
    // STEP 1: TRIG HIGH for 10 us
    digitalWrite(2, HIGH);

    TCNT1 = 0;
    TIFR1 = 2;
    TCCR1B = 10;

    while ((TIFR1 & 2) == 0)
    {
    }

    TCCR1B = 0;
    digitalWrite(2, LOW);

    // STEP 2: Wait for ECHO HIGH
    TCNT1 = 0;
    TCCR1B = 2;

    while ((PIND & 8) == 0 && TCNT1 < 60000)
    {
    }

    // No ECHO received
    if ((PIND & 8) == 0)
    {
        TCCR1B = 0;
        Serial.println("No Echo");
        delay(500);
        return;
    }

    // STEP 3: Measure ECHO HIGH duration
    TCNT1 = 0;

    while ((PIND & 8) != 0 && TCNT1 < 60000)
    {
    }

    // Store timer count
    echoTicks = TCNT1;

    TCCR1B = 0;

    //Calculate distance
    distance = echoTicks / 116;

    Serial.print("Echo Ticks = ");
    Serial.println(echoTicks);

    Serial.print("Distance = ");
    Serial.print(distance);
    Serial.println(" cm");

    delay(500);
}
