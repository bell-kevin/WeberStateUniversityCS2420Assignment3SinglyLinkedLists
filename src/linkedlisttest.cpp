//Copyright 2023, Bradley Peterson, Weber State University, All rights reserved. (2/2023)
#include "linkedlist.cpp"
#include <sstream>
#include <chrono>
#include <iostream>
#include <set>
#include <stdexcept>
#include <cstring>
#include <string>

using std::cin;
using std::cout;
using std::cerr;
using std::endl;
using std::string;
using std::stringstream;
using std::set;
using std::stoi;

class DestructorTester {
public:
  static unsigned int getCount() {
    return count;
  }
  static unsigned int getTotalCopyCalls() {
    return totalCopyCalls;
  }
  DestructorTester() {
    count++;
  }
  DestructorTester(const DestructorTester& obj) {
    count++;
    totalCopyCalls++;
  }
  void operator=(const DestructorTester& obj) {
    // Not a constructor, so no new object is created here.  No need to increment count.
    totalCopyCalls++;
  }
  ~DestructorTester() {
    count--;
  }
private:
  static unsigned int count;
  static unsigned int totalCopyCalls;
};
unsigned int DestructorTester::count = 0;
unsigned int DestructorTester::totalCopyCalls = 0;


//This helps with testing, do not modify.
bool checkTest(int testNum, int& correct, int whatItShouldBe, int whatItIs) {

  if (whatItShouldBe == whatItIs) {
    correct++;
    cout << "Passed " << testNum << endl;
    return true;
  }
  else {
    cout << "***Failed test " << testNum << " *** " << endl << "   Output was " << whatItIs << endl << "   Output should have been " << whatItShouldBe << endl;
    cout << "The unit test checker is closing down the program now due to a failed test" << endl;
    exit(1);
    return false;
  }
}


//This helps with testing, comment it in when ready, but do not modify the code.
bool checkTest(int testNum, int& correct, string whatItShouldBe, string whatItIs) {

  if (whatItShouldBe == whatItIs) {
    correct++;
    cout << "Passed " << testNum << endl;
    return true;
  }
  else {
    if (whatItShouldBe == "") {
      cout << "***Failed test " << testNum << " *** " << endl << "   Output was " << whatItIs << endl << "   Output should have been blank. " << endl;
    }
    else {
      cout << "***Failed test " << testNum << " *** " << endl << "   Output was " << whatItIs << endl << "   Output should have been " << whatItShouldBe << endl;
    }
    cout << "The unit test checker is closing down the program now due to a failed test" << endl;
    exit(1);
    return false;
  }
}

//This helps with testing, do not modify.
bool checkTestMemory(int testNum, int& correct, int whatItShouldBe, int whatItIs) {

  if (whatItShouldBe == whatItIs) {
    correct++;
    cout << "Passed " << testNum << endl;
    return true;
  }
  else {
    cout << "***Failed test " << testNum << ". You have a memory leak. " << endl;
    return false;
  }
}

//This helps with testing, do not modify.
bool checkTestMemory2(int testNum, int& correct, int beforeTotalCopyCalls, int afterTotalCopyCalls) {

  if (beforeTotalCopyCalls == afterTotalCopyCalls) {
    correct++;
    cout << "Passed " << testNum << endl;
    return true;
  }
  else {
    cout << "***Failed test " << testNum << "You didn't move the pointers around, you copied values " << (afterTotalCopyCalls - beforeTotalCopyCalls) << " times." << endl;
    return false;
  }
}

//This helps with testing, do not modify.
bool testGetFifthElement() {
  
  int testNum = 1;
  int correct = 0;
  cout << "--------testGetFifthElement Tests--------" << endl;

  SinglyLinkedList<int>* si = new SinglyLinkedList<int>;
  for (int i = 10; i < 20; i++) {
    si->pushBack(i);
  }

  //Test just to make sure the data went in the list. 
  checkTest(testNum++, correct, "10 11 12 13 14 15 16 17 18 19", si->getStringFromList()); // 1

  //Test retrieving item. 
  int item = si->getFifthElement();
  checkTest(testNum++, correct, 14, item); // 2
  delete si;

  si = new SinglyLinkedList<int>;
  for (int i = 10; i < 15; i++) {
    si->pushBack(i);
  }
  //Test just to make sure the data went in the list. 
  checkTest(testNum++, correct, "10 11 12 13 14", si->getStringFromList()); // 3

  //Test retrieving item. 
  item = si->getFifthElement();
  checkTest(testNum++, correct, 14, item); // 4
  delete si;


  si = new SinglyLinkedList<int>;
  for (int i = 10; i < 14; i++) {
    si->pushBack(i);
  }
  //Test just to make sure the data went in the list. 
  checkTest(testNum++, correct, "10 11 12 13", si->getStringFromList()); // 5

  //Try to access out of bounds.  
  string caughtError = "";
  try {
    item = si->getFifthElement();
  }
  catch (std::out_of_range&) {
    caughtError = "caught";
  }
  checkTest(testNum++, correct, "caught", caughtError); // 6
  delete si;

  SinglyLinkedList<string>* ss = new SinglyLinkedList<string>;
  ss->pushBack("Multi Pass");
  ss->pushBack("Lelu Dallas");
  ss->pushBack("BIG BADA BOOM");
  ss->pushBack("Bruce Willis");
  ss->pushBack("Fried Chicken");
  ss->pushBack("EEEAAAAAAAeeeaaaaaEEeeAAAEEaaaaAA");
  checkTest(testNum++, correct, "Fried Chicken", ss->getFifthElement()); // 8
  delete ss;
  return testNum - 1 == correct;

}


//This helps with testing, do not modify.
bool testInsertNewFifthElement() {

  int testNum = 1;
  int correct = 0;
  cout << "--------testInsertNewFifthElement Tests--------" << endl;

  SinglyLinkedList<int>* si = new SinglyLinkedList<int>;
  for (int i = 10; i < 20; i++) {
    si->pushBack(i);
  }

  //Test just to make sure the data went in the list. 
  checkTest(testNum++, correct, "10 11 12 13 14 15 16 17 18 19", si->getStringFromList()); // 1

  //Test inserting an item
  si->insertNewFifthElement(97);
  checkTest(testNum++, correct, "10 11 12 13 97 14 15 16 17 18 19", si->getStringFromList()); // 2
  delete si;

  si = new SinglyLinkedList<int>;
  for (int i = 10; i < 15; i++) {
    si->pushBack(i);
  }
  //Test just to make sure the data went in the list. 
  checkTest(testNum++, correct, "10 11 12 13 14", si->getStringFromList()); // 3

  //Test inserting an item
  si->insertNewFifthElement(97);
  checkTest(testNum++, correct, "10 11 12 13 97 14", si->getStringFromList()); // 4
  delete si;

  si = new SinglyLinkedList<int>;
  for (int i = 10; i < 14; i++) {
    si->pushBack(i);
  }
  //Test just to make sure the data went in the list. 
  checkTest(testNum++, correct, "10 11 12 13", si->getStringFromList()); // 5

  //Test inserting an item
  si->insertNewFifthElement(97);
  checkTest(testNum++, correct, "10 11 12 13 97", si->getStringFromList()); // 6
  checkTest(testNum++, correct, 97, si->getLast()); // 7
  delete si;

  // Now test inserting an invalid option
  si = new SinglyLinkedList<int>;
  for (int i = 10; i < 13; i++) {
    si->pushBack(i);
  }
  si->insertNewFifthElement(1000);
  //Test just to make sure the data didn't go in at all and didn't crash.
  checkTest(testNum++, correct, "10 11 12", si->getStringFromList()); // 8

  delete si;
  return testNum - 1 == correct;

}

//This helps with testing, do not modify.
bool testDeleteFifthElement() {
  
  int testNum = 1;
  int correct = 0;
  cout << "--------testDeleteFifthElement Tests--------" << endl;

  // Note from the instructor: Please do not delete the actual movie.  It's very good and shouldn't be removed.

  SinglyLinkedList<int>* si = new SinglyLinkedList<int>;
  for (int i = 10; i < 20; i++) {
    si->pushBack(i);
  }

  //Test just to make sure the data went in the list. 
  checkTest(testNum++, correct, "10 11 12 13 14 15 16 17 18 19", si->getStringFromList()); // 1

  //Test deleting an item
  si->deleteFifthElement();
  checkTest(testNum++, correct, "10 11 12 13 15 16 17 18 19", si->getStringFromList()); // 2
  delete si;

  si = new SinglyLinkedList<int>;
  for (int i = 10; i < 16; i++) {
    si->pushBack(i);
  }
  //Test just to make sure the data went in the list. 
  checkTest(testNum++, correct, "10 11 12 13 14 15", si->getStringFromList()); // 3

  //Test deleting an item
  si->deleteFifthElement();
  checkTest(testNum++, correct, "10 11 12 13 15", si->getStringFromList()); // 4
  delete si;

  si = new SinglyLinkedList<int>;
  for (int i = 10; i < 15; i++) {
    si->pushBack(i);
  }
  //Test just to make sure the data went in the list. 
  checkTest(testNum++, correct, "10 11 12 13 14", si->getStringFromList()); // 5
  checkTest(testNum++, correct, 14, si->getLast()); // 6

  //Test deleting an item
  si->deleteFifthElement();
  checkTest(testNum++, correct, "10 11 12 13", si->getStringFromList()); // 7
  checkTest(testNum++, correct, 13, si->getLast()); // 8
  delete si;
  return testNum - 1 == correct;
}

//This helps with testing, do not modify.
bool testSwapFifthAndSeventhElement() {
  // Note from the instructor: Please do not delete the actual movie.  
  // It's very good and shouldn't be removed.
  int testNum = 1;
  int correct = 0;
  cout << "--------testSwapFifthAndSeventhElement Tests--------" << endl;


  SinglyLinkedList<int>* si = new SinglyLinkedList<int>;
  for (int i = 10; i < 20; i++) {
    si->pushBack(i);
  }

  //Test just to make sure the data went in the list. 
  checkTest(testNum++, correct, "10 11 12 13 14 15 16 17 18 19", si->getStringFromList()); // 1

  //Test swapping an item
  si->swapFifthAndSeventhElement();
  checkTest(testNum++, correct, "10 11 12 13 16 15 14 17 18 19", si->getStringFromList()); // 2

  delete si;

  si = new SinglyLinkedList<int>;
  for (int i = 10; i < 17; i++) {
    si->pushBack(i);
  }

  //Test just to make sure the data went in the list. 
  checkTest(testNum++, correct, "10 11 12 13 14 15 16", si->getStringFromList()); // 3

  //Test swapping an item
  si->swapFifthAndSeventhElement();
  checkTest(testNum++, correct, "10 11 12 13 16 15 14", si->getStringFromList()); // 4
  checkTest(testNum++, correct, 14, si->getLast()); // 5
  delete si;

  SinglyLinkedList<DestructorTester>* dt = new SinglyLinkedList<DestructorTester>();
  for (int i = 0; i < 10; i++) {
    dt->pushBack(DestructorTester());
  }
  unsigned int beforeTotalCopyCalls = DestructorTester::getTotalCopyCalls();
  dt->swapFifthAndSeventhElement();
  unsigned int afterTotalCopyCalls = DestructorTester::getTotalCopyCalls();
  checkTestMemory(testNum++, correct, 10, DestructorTester::getCount()); // 7
  checkTestMemory2(testNum++, correct, beforeTotalCopyCalls, afterTotalCopyCalls); // 8
  delete dt;
  checkTestMemory(testNum++, correct, 0, DestructorTester::getCount()); // 9
  
  return testNum - 1 == correct;

}

bool testDestruction() {
  int testNum = 1;
  int correct = 0;
  cout << "--------testDestruction Tests--------" << endl;
  {
    
    SinglyLinkedList<DestructorTester>* dt = new SinglyLinkedList<DestructorTester>();
    for (int i = 0; i < 10; i++) {
      dt->pushBack(DestructorTester());
    }
    dt->getFifthElement();
    checkTestMemory(testNum++, correct, 10, DestructorTester::getCount()); // 1


    delete dt;
    checkTestMemory(testNum++, correct, 0, DestructorTester::getCount()); // 2

  }
  {
    SinglyLinkedList<DestructorTester>* dt = new SinglyLinkedList<DestructorTester>();
    for (int i = 0; i < 10; i++) {
      dt->pushBack(DestructorTester());
    }
    dt->insertNewFifthElement(DestructorTester());
    checkTestMemory(testNum++, correct, 11, DestructorTester::getCount()); // 3

    delete dt;
    checkTestMemory(testNum++, correct, 0, DestructorTester::getCount()); // 4

  }
  {
    SinglyLinkedList<DestructorTester>* dt = new SinglyLinkedList<DestructorTester>();
    for (int i = 0; i < 10; i++) {
      dt->pushBack(DestructorTester());
    }
    dt->deleteFifthElement();
    checkTestMemory(testNum++, correct, 9, DestructorTester::getCount()); // 5

    delete dt;
    checkTestMemory(testNum++, correct, 0, DestructorTester::getCount()); // 6

  }
  
  return testNum - 1 == correct;

}
void pressAnyKeyToContinue() {
  cout << "Press enter to continue...";

  cin.get();

}


int main(int argc, char** argv) {

  int test = 0;
  int count = 0;

  if (argc > 1) {
    test = stoi(argv[1]);
  }
  switch (test) {
  case 0:
    if (testGetFifthElement()) count++;
    if (testInsertNewFifthElement()) count++;
    if (testDeleteFifthElement()) count++;
    if (testSwapFifthAndSeventhElement()) count++;
    if (testDestruction()) count++;
    cout << "----------------" << endl;
    cout << "Passed " << count << " out of 5 group tests" << endl;
    cout << "--End of tests--" << endl;
    return count != 5;
  case 1:
    return !testGetFifthElement();
  case 2:
    return !testInsertNewFifthElement();
  case 3:
    return !testDeleteFifthElement();
  case 4:
    return !testSwapFifthAndSeventhElement();
  case 5:
    return !testDestruction();
  }
}
