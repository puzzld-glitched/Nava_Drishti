#include "choices.h"
#include "dashboard.h"
#include "transcription.h"
#include "chatbot.h"
int a=1;
void setup() {

  
  Serial1.begin(9600);    
  dashboard_display1();
  Serial1.println("Here!");
  delay(1000);
  Serial1.println("here!");
  
}

void loop() {
  
  while(Serial1.available()==0){

  }
  String input = Serial1.readString();  
  Serial1.println(input);
  if(input.equals("down") && a!=7){
    a++;
  }else if(input.equals("up") && a!=1){
    a--;
  }else if(input.equals("enter")){
    switch(a){
      case 1:
        dashboard();
        break;
      case 2:
        disbegin();
        transcript();
        break;
      case 3:
        disbegin1();
        chatbot();
        break;
      case 4:
        disbegin();
        Notify();
        break;
      case 5:
        disbegin1();
        timer();
        break;
      case 6:
        Test();
        break;
      case 7:
        Man();
        break;

    }

  }
  
  callFunction(a);
// 5-second delay before allowing new input
}
