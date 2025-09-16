/*
 * Name: Pranav Krishnan
 * EID: PK23377
 * PA7
 * Santacruz, Fall 2023
 */

 #include "Customer.h"
 #include "CustomerDB.h"
 #include "UTString.h"
 #include <iostream>
 #include <stdio.h>
 
 void readString(UTString &);
 void readNum(int &);
 
 CustomerDB database;
 
 int num_books = 0;
 int num_dice = 0;
 int num_figures = 0;
 int num_towers = 0;
 
 /* clear the inventory and reset the customer database to empty */
 void reset(void) {
   database.clear();
   num_books = 0;
   num_dice = 0;
   num_figures = 0;
   num_towers = 0;
 }
 
 /*
  * selectInventItem is a convenience function that allows you
  * to obtain a pointer to the inventory record using the item type name
  * word must be "Books", "Dice", "Figures" or "Towers"
  * for example the expression *selectInventItem("Books") returns the
  * current global variable for the number of books in the inventory
  */
 int *selectInventItem(UTString word) {
   if (word == "Books") {
     return &num_books;
   } else if (word == "Dice") {
     return &num_dice;
   } else if (word == "Figures") {
     return &num_figures;
   } else if (word == "Towers") {
     return &num_towers;
   }
 
   /* NOT REACHED */
   return 0;
 }
 
 /*
  * this overload of selectInventItem is similar to selectInventItem above,
  * however this overload takes a Customer as a second argument and selects the
  * data member of that Customer that matches "word". The function returns a
  * pointer to one of the three data members from the specified customer.
  */
 int *selectInventItem(UTString word, Customer &cust) {
   if (word == "Books") {
     return &cust.books;
   } else if (word == "Dice") {
     return &cust.dice;
   } else if (word == "Figures") {
     return &cust.figures;
   } else if (word == "Towers") {
     return &cust.towers;
   }
 
   /* NOT REACHED */
   return 0;
 }
 
 /*
  * findMax searches through the CustomerDB "database" and returns the Customer
  * who has purchased the most items of the specified type.
  * type must be one of "Books", "Dice", "Figures" or "Towers".
  *
  * Note: if two or more Customers are tied for having purchased the most of that
  * item type then findMax returns the first Customer in the CustomerDB who has
  * purchased that maximal quantity.
  *
  * Note: in the special case (invalid case) where there are zero Customers in
  * the CustomerDB, fundMax returns a null pointer (0)
  */
 Customer *findMax(UTString type) {
   Customer *result = 0;
   int max = 0;
   for (int k = 0; k < database.size(); k += 1) {
     Customer& cust = database[k];
     int *p = selectInventItem(type, cust);
     if (*p > max) {
       max = *p;
       result = &cust;
     }
   }
 
   return result;
 }
 
 void processPurchase() {
   UTString name;
   UTString item;
   int quantity;
   readString(name);
   readString(item);
   readNum(quantity);
   if (quantity == 0) {
    return; 
   }

   int* ptrtoitem = selectInventItem(item);
 
   if(*ptrtoitem < quantity){
     std::cout << "Sorry " << name.c_str() << ", we only have " 
     << *ptrtoitem << " " << item.c_str() << std::endl;
     return; 
   }
   if (ptrtoitem != nullptr) {
       *ptrtoitem -= quantity;
   }
   
   Customer& cust = database[name];
   int* itemptr = selectInventItem(item, cust);
   if (itemptr != nullptr) {
   (*itemptr) += quantity;
   }
   
 }
 
 void processReturn() {
   UTString name;
   UTString item;
   int quantity;
   readString(name);
   readString(item);
   readNum(quantity);
   if (quantity == 0) {
    return; 
   }
   if (!database.isMember(name)) {
     std::cout << "Sorry " << name.c_str() 
               << ", we do not have you in our database" << std::endl;
     return;
   }
   // Only pull customer data if they exist as to not make another one!
   Customer& cust = database[name];
   int* itemptr = selectInventItem(item, cust);
   if(*itemptr < quantity){
     std::cout << name.c_str() << ", you do not have " 
     << quantity << " " << item.c_str() << std::endl;
     return; 
     
 
   }
   *itemptr -= quantity;
   int* ptrtoitem = selectInventItem(item);
   if (ptrtoitem != nullptr) {
       *ptrtoitem += quantity;
   }
   //printf("user returend x items ");
   
 }
 
 
 void processSummarize() {
   // Use new lines for C-style
   std::cout << "There are " << num_books << " Books " 
               << num_dice << " Dice " 
               << num_figures << " Figures and " 
               << num_towers << " Towers in inventory" << std::endl;
 
    std::cout << "we have had a total of " << database.size() 
               << " different customers" << std::endl;
   
   // Find Maxes 
   Customer* maxBooks = findMax("Books");
   Customer* maxTowers = findMax("Towers");
   Customer* maxDice = findMax("Dice");
   Customer* maxFigures = findMax("Figures");
 
 
 
   if (maxBooks && maxBooks->books > 0) {
     std::cout << maxBooks->name.c_str() << " has purchased the most Books (" 
     << maxBooks->books << ")" << std::endl;
   } else {
     std::cout << "no one has purchased any Books" << std::endl;
   }
   if (maxDice != nullptr && maxDice->dice > 0) {
     std::cout << maxDice->name.c_str() << " has purchased the most Dice (" 
               << maxDice->dice << ")" << std::endl;
   } else {
     std::cout << "no one has purchased any Dice" << std::endl;
   }
   if (maxFigures != nullptr && maxFigures->figures > 0) {
     std::cout << maxFigures->name.c_str() << " has purchased the most Figures (" 
               << maxFigures->figures << ")" << std::endl;
   } else {
     std::cout << "no one has purchased any Figures" << std::endl;
   }
   if (maxTowers != nullptr && maxTowers->towers > 0) {
     std::cout << maxTowers->name.c_str() << " has purchased the most Towers (" 
               << maxTowers->towers << ")" << std::endl;
   } else {
     std::cout << "no one has purchased any Towers" << std::endl;
   }
 }
 
 
 void processInventory() {
   UTString item;
   int quantity;

   readString(item);
   readNum(quantity);
   int* ptrtoitem = selectInventItem(item);
   if (ptrtoitem != nullptr) {
       *ptrtoitem += quantity;
   }
     
 }