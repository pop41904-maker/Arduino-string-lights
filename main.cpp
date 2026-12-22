#include <Arduino.h>

//     Led state
const byte led_error = 13;
const byte led_state = 12;
const byte led_modes = 11;
boolean led_flag = 0;

//     Button state
const byte button_mode = 3;
const byte button_state = 2;
boolean button_flag = 0;
boolean mode_btn_flag = 0;

//   Other state
byte flag_mode = 0;
boolean error_state = 0;

//   Timers for millis
unsigned long mode_timer = 0;
unsigned long error_timer = 0;
unsigned long debounce_timer = 0;
byte mode_step = 0;
int fade_val = 0;
int fade_dir = 1;

//        Functions 
void mode_first(byte led_mode);
void mode_second(byte led_mode);
void mode_third(byte led_mode);
void mode_fourth(byte led_mode);

void setup() {
  Serial.begin(9600);
  pinMode(led_error, OUTPUT);
  pinMode(led_state, OUTPUT);
  pinMode(led_modes, OUTPUT);
  pinMode(button_state, INPUT_PULLUP);
  pinMode(button_mode, INPUT_PULLUP);
  Serial.println("Program start!");
}

void loop() {
  if (millis() - debounce_timer < 10) return;
  debounce_timer = millis();

  boolean mode_change = !digitalRead(button_mode);
  boolean start_program = !digitalRead(button_state);

//      Error check
  if (error_state == 1) {
    if (error_timer == 0) {
      Serial.println("Error state! Resetting mode to 0."); 
      digitalWrite(led_state, LOW);
      digitalWrite(led_error, HIGH);
      error_timer = millis();
    } else if (millis() - error_timer >= 150) {
      digitalWrite(led_error, LOW);
      led_flag = 1;
      digitalWrite(led_state, HIGH);
      flag_mode = 0;
      error_state = 0;
      error_timer = 0;
    }
    return;
  }

//         <----------       Change modes       ---------->
  if (mode_change == HIGH && led_flag == HIGH && mode_btn_flag == LOW) {
    mode_btn_flag = HIGH;
    flag_mode++;
    
//         <----------   Reset Animations mode   ---------->
    mode_step = 0;
    fade_val = 0;
    fade_dir = 1;
    mode_timer = millis();
    
    digitalWrite(led_error, LOW);
    Serial.print("Now mode is active: ");
    Serial.println(flag_mode);
  }
  if (mode_change == LOW && mode_btn_flag == HIGH) {
    mode_btn_flag = LOW;
  }

//            on/off main program
  if (start_program == HIGH && button_flag == LOW) {
    button_flag = HIGH;
    led_flag = !led_flag;
    digitalWrite(led_state, led_flag);
    if (led_flag == LOW) {
      digitalWrite(led_modes, LOW);
    } else {
      mode_step = 0;
      fade_val = 0;
      fade_dir = 1;
      mode_timer = millis();
    }
    Serial.print("LED state: ");
    Serial.println(led_flag);
  }
  if (start_program == LOW && button_flag == HIGH) {
    button_flag = LOW;
  }

//  All activate modes
  if (led_flag == HIGH) {
    if (flag_mode == 0) {
      digitalWrite(led_modes, LOW);
    } else if (flag_mode == 1) {
      mode_first(led_modes);
    } else if (flag_mode == 2) {
      mode_second(led_modes);
    } else if (flag_mode == 3) {
      mode_third(led_modes);
    } else if (flag_mode == 4) {
      mode_fourth(led_modes);
    } else {
      error_state = 1;
      led_flag = 0;
      digitalWrite(led_state, LOW);
    }
  }
}

//        First mode
void mode_first(byte led_mode) {
  unsigned long current = millis();
  if (mode_step == 0) {
    digitalWrite(led_mode, LOW);
    if (current - mode_timer >= 500) {
      mode_timer = current;
      mode_step = 1;
    }
  } else if (mode_step == 1) {
    digitalWrite(led_mode, HIGH);
    if (current - mode_timer >= 1000) {
      mode_timer = current;
      mode_step = 2;
    }
  } else if (mode_step == 2) {
    digitalWrite(led_mode, LOW);
    if (current - mode_timer >= 500) {
      mode_timer = current;
      mode_step = 0;
    }
  }
}

//         Second mode
void mode_second(byte led_mode) {
  if (millis() - mode_timer >= 6) {
    mode_timer = millis();
    analogWrite(led_mode, fade_val);
    fade_val += fade_dir;
    if (fade_val >= 255) {
      fade_val = 255;
      fade_dir = -1;
    } else if (fade_val <= 0) {
      fade_val = 0;
      fade_dir = 1;
    }
  }
}

//         Third mode
void mode_third(byte led_mode) {
  unsigned long current = millis();
  if (mode_step == 0) {
    digitalWrite(led_mode, HIGH);
    if (current - mode_timer >= 75) {
      mode_timer = current;
      mode_step = 1;
    }
  } else {
    digitalWrite(led_mode, LOW);
    if (current - mode_timer >= 75) {
      mode_timer = current;
      mode_step = 0;
    }
  }
}

//         Fourth mode
void mode_fourth(byte led_mode) {
  if (millis() - mode_timer >= 2) {
    mode_timer = millis();
    analogWrite(led_mode, fade_val);
    fade_val += fade_dir;
    if (fade_val >= 255) {
      fade_val = 255;
      fade_dir = -1;
    } else if (fade_val <= 0) {
      fade_val = 0;
      fade_dir = 1;
    }
  }
}
