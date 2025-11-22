#include "RailFenceCipher.h"

/*
 * definition of the constructor
 */
/*TODO: write your code*/
RailFenceCipher::RailFenceCipher(int r):Cipher("Rail Fence"){rail = r;}

/*
 * definition of encode()
 */
bool RailFenceCipher::encode(string msg) {
  /*TODO: write your code*/
  encoded = msg; //matches size of strings
  char** railArray = new char*[rail]; //creates a new pointer to each row of the rail
  bool goingDown = 1;
  int row = 0;
  for(int i = 0; i < rail; i++){
    railArray[i] = new char[msg.size()]; //creates columns for each row of rail
  }
  for(int i = 0; i < rail; i++){
    for(int j = 0; j < msg.size(); j++){
      railArray[i][j] = '*'; //fills the array with arbitary values
    }
  }
  
  for(int i = 0; i < msg.size(); i++){
    if(isValidCharacter(msg.at(i))){
      railArray[row][i] = msg.at(i); //adds the message into the rail in a zigzag pattern
      if(row >= rail-1){ //if the bottom of the rail is reached, go back up
        goingDown = 0;
      }else if(row <= 0){ //if the top of the rail is reached, go back down
        goingDown = 1;
      }
      if(goingDown == 1){
        row++;
      }else {
        row--;
      }
    }else {
      for(int i = 0; i < rail; i++){//deallocate memory upon failure
        delete[] railArray[i];
      }
        delete[] railArray;
        return 0;
    }
  }
  int k = 0;
  for(int i = 0; i < rail; i++){ 
    for(int j = 0; j < msg.size(); j++){ //goes through array in left-to-right top-to-bottom order
      if(railArray[i][j] != '*'){ //reads every member that is part of the encoded message
        encoded.at(k) = railArray[i][j]; //store result in encoded member variable
        k++;
      }
    }
  }
  for(int i = 0; i < rail; i++){//deallocate memory
      delete[] railArray[i];
  }
  delete[] railArray;
  return 1;
}

/*
 * definition of decode()
 */
bool RailFenceCipher::decode(string msg) {
  /*TODO: write your code*/
  decoded = msg; //sets size of resulting string
  char** railArray = new char*[rail];//creates a new pointer to each row
  bool goingDown = 0;
  int row = 0;
  for(int i = 0; i < rail; i++){
    railArray[i] = new char[msg.size()];//creates columns for each row
  }
  for(int i = 0; i < rail; i++){
    for(int j = 0; j < msg.size(); j++){
      railArray[i][j] = '#'; //fills array with arbitrary character
    }
  }
  for(int i = 0; i < msg.size(); i++){
      railArray[row][i] = '*'; //fills each location that should be part of decoding with a placeholder character
      if(row >= rail-1){//if the bottom of the rail is reached, go back up
        goingDown = 0;
      }else if(row <= 0){//if the top of the rail is reached, go back down
        goingDown = 1;
      }
      if(goingDown == 1){
        row++;
      }else {
        row--;
      }
  }
  row = 0;
  goingDown = 0;
  int k = 0;
  for(int i = 0; i < rail; i++){
    for(int j = 0; j < msg.size(); j++){
      if(railArray[i][j] == '*'){
        railArray[i][j] = msg.at(k); //enters the encoded message into locations where placeholder character was entered
        k++;
      }
    }
  }
  k = 0;
  for(int i = 0; i < msg.size(); i++){
    if(isValidCharacter(msg.at(i))){
      decoded.at(k) = railArray[row][i];//reads through the array in a zigzag pattern
      k++;
      if(row >= rail-1){//if the bottom of the rail is reached, go back up
        goingDown = 0;
      }else if(row <= 0){//if the top of the rail is reached, go back down
        goingDown = 1;
      }
      if(goingDown == 1){
        row++;
      }else {
        row--;
      }
    }else {
      for(int i = 0; i < rail; i++){//deallocate memory upon failure
        delete[] railArray[i];
      }
        delete[] railArray;
        return 0;
    }
  }
  for(int i = 0; i < rail; i++){//deallocate memory upon conclusion
      delete[] railArray[i];
  }
  delete[] railArray;
  return 1;
}
