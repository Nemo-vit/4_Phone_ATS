// Незанимаемые телефонные номера: 01, 02, 03
// Линии 22 присвоивоить порядковый номер 1
// Линии 23 присвоивоить порядковый номер 2
// Линии 24 присвоивоить порядковый номер 3
// Линии 25 присвоивоить порядковый номер 4

#define phone_1 25
#define phone_2 36
#define phone_3 68
#define phone_4 74

// Номеронаберателю линии 22 (ph1) присвоивоить пин 22
// Номеронаберателю линии 23 (ph2) присвоивоить пин 23
// Номеронаберателю линии 24 (ph3) присвоивоить пин 24
// Номеронаберателю линии 25 (ph4) присвоивоить пин 25

#define phone_1_nn 22
#define phone_2_nn 23
#define phone_3_nn 24
#define phone_4_nn 25

// Кнопке линии 22 (ph1) присвоивоить пин 4
// Кнопке линии 23 (ph2) присвоивоить пин 5
// Кнопке линии 24 (ph3) присвоивоить пин 6
// Кнопке линии 25 (ph4) присвоивоить пин 7

#define phone_1_button 4
#define phone_2_button 5
#define phone_3_button 6
#define phone_4_button 7

// Зумеру линии 22 (ph1) присвоивоить пин 8
// Зумеру линии 23 (ph2) присвоивоить пин 9
// Зумеру линии 24 (ph3) присвоивоить пин 10
// зумеру линии 25 (ph4) присвоивоить пин 11

#define phone_1_buz 8
#define phone_2_buz 9
#define phone_3_buz 10
#define phone_4_buz 11

int holded_lines_1_1 = 0;
int holded_lines_1_2  = 0;
int holded_lines_1_time = 0; 
int holded_lines_2_1 = 0; 
int holded_lines_2_2 = 0;
int holded_lines_2_time = 0; 
bool phone_holded = 0;
int ticks = 0;
int last_tick_time = 0;
int now_time = 0;
bool tick_start = 0;
bool tick_end = 0;
bool first_number = 0;
int call_number = 0;
bool err = 0;
bool in_call_process = 1;
bool z = 0;

void calling(int line = 0)
{
  //--------------------------------- Набор номера ---------------------------------
  while (in_call_process)
  {
    switch (line)
    {
      case phone_1: z = digitalRead(phone_1_nn); break;
      case phone_2: z = digitalRead(phone_2_nn); break;
      case phone_3: z = digitalRead(phone_3_nn); break;
      case phone_4: z = digitalRead(phone_4_nn); break;
    }
    Serial.print("z - ");
    if (z==1)
      Serial.println(z);
    if (z==1 && !tick_start && !tick_end)
    {
      tick_start = 1;
    }
    else if (z==0 && tick_start && !tick_end)
    {
      tick_end = 1;
    }
    else if (z==0 && tick_start && tick_end)
    {
      tick_end = 0;
      tick_start = 0;
      ticks = ticks + 1;
      last_tick_time = millis();
    }
    now_time = millis();
    if (ticks != 0 && (now_time-last_tick_time)>500)
    {
      if (ticks == 10)
      {
        ticks = 0;
      }
      if (first_number)
      {
        call_number = call_number+ticks;
        Serial.println();
        Serial.print("Номером -");
        Serial.print(line);
        Serial.print("- был набран номер -");
        Serial.print(call_number);
        Serial.println("- ");
        first_number = 0;
        switch (call_number)
        {
          case phone_1: phone_holded = digitalRead(phone_1_button); break;
          case phone_2: phone_holded = digitalRead(phone_2_button); break;
          case phone_3: phone_holded = digitalRead(phone_3_button); break;
          case phone_4: phone_holded = digitalRead(phone_4_button); break;
        }
        if (call_number == 1 || call_number == 2 ||call_number == 3)
        {
          Serial.print("Вы звоните в специальную службу ");
          Serial.print("0"); Serial.print(call_number);
          switch (call_number)
          {
            case 1: Serial.println(" - пожарная."); break;
            case 2: Serial.println(" - полиция."); break;
            case 3: Serial.println(" - скорая помощь."); break;
          }
        }
        else if (call_number == line)
        {
          Serial.println("Вы не можете позвонить самому себе.");
        }
        else if ((call_number == phone_1 || call_number == phone_2 || call_number == phone_3 || call_number == phone_4)  && !phone_holded)
        {
          if (holded_lines_1_1 == 0 && holded_lines_1_2 == 0)
          {
            holded_lines_1_1 = line;
            holded_lines_1_2 = call_number;
            holded_lines_1_time = millis();
            Serial.print("Соединение линий ");
            Serial.print(line);
            Serial.print(" и ");
            Serial.print(call_number);
            Serial.println("...");
            switch (call_number)
            {
              case phone_1: tone(phone_1_buz, 3500, 1000); break;
              case phone_2: tone(phone_2_buz, 3500, 1000); break;
              case phone_3: tone(phone_3_buz, 3500, 1000); break;
              case phone_4: tone(phone_4_buz, 3500, 1000); break;
            }
          }
          else if (holded_lines_2_1 == 0 && holded_lines_2_2 == 0)
          {
            holded_lines_2_1 = line;
            holded_lines_2_2 = call_number;
            holded_lines_2_time = millis();
            Serial.print("Соединение линий ");
            Serial.print(line);
            Serial.print(" и ");
            Serial.print(call_number);
            Serial.println("...");
            switch (call_number)
            {
              case phone_1: tone(phone_1_buz, 3500, 1000); break;
              case phone_2: tone(phone_2_buz, 3500, 1000); break;
              case phone_3: tone(phone_3_buz, 3500, 1000); break;
              case phone_4: tone(phone_4_buz, 3500, 1000); break;
            }
          }          
          else
          {
            Serial.println("Произошла ошибка соединения.");  
          }
        }
        else if ((call_number == phone_1 || call_number == phone_2 || call_number == phone_3 || call_number == phone_4)  && phone_holded)
        {
          Serial.print("Линия абонента ");
          Serial.print(call_number);
          Serial.println(" занята.");
        }
        else
        {
          Serial.println("Такого номера не существует.");
        }
        call_number = 0;
        err = 1;
        in_call_process = 0;
      }
      if (!first_number && !err)
      {
        call_number = 10*ticks;
        first_number = 1;
      }
      err = 0;
      ticks = 0;
    }
  }
  in_call_process = 1;
  //--------------------------------------------------------------------------------
}

void setup() {
  pinMode(phone_1_button, INPUT_PULLUP);
  pinMode(phone_2_button, INPUT_PULLUP);
  pinMode(phone_3_button, INPUT_PULLUP);
  pinMode(phone_4_button, INPUT_PULLUP);
  pinMode(phone_1_nn, INPUT_PULLUP);
  pinMode(phone_2_nn, INPUT_PULLUP);
  pinMode(phone_3_nn, INPUT_PULLUP);
  pinMode(phone_4_nn, INPUT_PULLUP);
  pinMode(phone_1_buz, OUTPUT);
  pinMode(phone_2_buz, OUTPUT);
  pinMode(phone_3_buz, OUTPUT);
  pinMode(phone_4_buz, OUTPUT);
  Serial.begin(9600);
  Serial.print("Текущие номера телефонов: "); Serial.print(phone_1); Serial.print(", "); Serial.print(phone_2); Serial.print(", "); Serial.print(phone_3); Serial.print(", "); Serial.println(phone_4);
}

void loop(){
  int now_t = millis();
  //---------------------------------------- Завершение звонка 1 линии ----------------------------------------
  if (holded_lines_1_1 !=0 && holded_lines_1_2 !=0 && abs(now_t - holded_lines_1_time)>10000)
  {
    int temp_phone_button_1_1 = 0;
    switch (holded_lines_1_1)
    {
      case phone_1: temp_phone_button_1_1 = digitalRead(phone_1_button); break;
      case phone_2: temp_phone_button_1_1 = digitalRead(phone_2_button); break;
      case phone_3: temp_phone_button_1_1 = digitalRead(phone_3_button); break;
      case phone_4: temp_phone_button_1_1 = digitalRead(phone_4_button); break;
    }
    int temp_phone_button_1_2 = 0;
    switch (holded_lines_1_2)
    {
      case phone_1: temp_phone_button_1_2 = digitalRead(phone_1_button); break;
      case phone_2: temp_phone_button_1_2 = digitalRead(phone_2_button); break;
      case phone_3: temp_phone_button_1_2 = digitalRead(phone_3_button); break;
      case phone_4: temp_phone_button_1_2 = digitalRead(phone_4_button); break;
    }
    if (!temp_phone_button_1_1 || !temp_phone_button_1_2)
    {
      Serial.println();
      Serial.print("Звонок между ");
      Serial.print(holded_lines_1_1);
      Serial.print(" и ");
      Serial.print(holded_lines_1_2);
      Serial.println(" завершён.");
      holded_lines_1_1 = 0;
      holded_lines_1_2 = 0;
      holded_lines_1_time = 0;
    }
  }
  //-----------------------------------------------------------------------------------------------------------
  //---------------------------------------- Завершение звонка 2 линии ----------------------------------------
  if (holded_lines_2_1 !=0 && holded_lines_2_2 !=0 && abs(now_t - holded_lines_2_time)>10000)
  {
    int temp_phone_button_2_1 = 0;
    switch (holded_lines_2_1)
    {
      case phone_1: temp_phone_button_2_1 = digitalRead(phone_1_button); break;
      case phone_2: temp_phone_button_2_1 = digitalRead(phone_2_button); break;
      case phone_3: temp_phone_button_2_1 = digitalRead(phone_3_button); break;
      case phone_4: temp_phone_button_2_1 = digitalRead(phone_4_button); break;
    }
    int temp_phone_button_2_2 = 0;
    switch (holded_lines_2_2)
    {
      case phone_1: temp_phone_button_2_2 = digitalRead(phone_1_button); break;
      case phone_2: temp_phone_button_2_2 = digitalRead(phone_2_button); break;
      case phone_3: temp_phone_button_2_2 = digitalRead(phone_3_button); break;
      case phone_4: temp_phone_button_2_2 = digitalRead(phone_4_button); break;
    }
    if (!temp_phone_button_2_1 || !temp_phone_button_2_2)
    {
      Serial.println();
      Serial.print("Звонок между ");
      Serial.print(holded_lines_2_1);
      Serial.print(" и ");
      Serial.print(holded_lines_2_2);
      Serial.println(" завершён.");
      holded_lines_2_1 = 0;
      holded_lines_2_2 = 0;
      holded_lines_2_time = 0;
    }
  }
  //-----------------------------------------------------------------------------------------------------------
  
  bool ph1_signal = digitalRead(phone_1_nn);
  //Serial.print(ph1_signal); Serial.print(" ");
  if (ph1_signal==1)
    calling(phone_1);
  bool ph2_signal = digitalRead(phone_2_nn);
  //Serial.print(ph2_signal); Serial.print(" ");
  if (ph2_signal==1)
    calling(phone_2);
  bool ph3_signal = digitalRead(phone_3_nn);
  //Serial.print(ph3_signal); Serial.print(" ");
  if (ph3_signal==1)
    calling(phone_3);
  bool ph4_signal = digitalRead(phone_4_nn);
  //Serial.println(ph4_signal);
  if (ph4_signal==1)
    calling(phone_4);
}
