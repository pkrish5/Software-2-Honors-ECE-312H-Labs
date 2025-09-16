/*
 * Name: Pranav Krishnan
 * EID: PK23377
 * PA7
 * Santacruz, Fall 2023
 */
#include <iostream>
#include <cassert>
#include "UTString.h"
#include "CustomerDB.h"

using namespace std;

const int default_capacity = 1;

Customer::Customer(UTString name) { // done, please do not edit
    this->books = 0;
    this->dice = 0;
    this->figures = 0;
    this->towers = 0;
    this->name = name;
}

CustomerDB::CustomerDB(void) { // done, please do not edit
    this->capacity = default_capacity;
    this->data = new Customer[this->capacity];
    this->length = 0;
}

int CustomerDB::size(void) { // done, please do not edit
    return this->length;
}

CustomerDB::~CustomerDB(void) { // done, please do not edit
    delete[] this->data;
}



void CustomerDB::clear(void) { // done, please do not edit
    delete[] this->data;
    this->capacity = default_capacity;
    this->data = new Customer[this->capacity];
    this->length = 0;
}

Customer& CustomerDB::operator[](int k) { // done, please do not edit
    assert(k >= 0 && k < this->length);
    return this->data[k];
}

Customer& CustomerDB::operator[](UTString name) { // not done, your effort goes here
 for(int i = 0; i< this->length; i++){
        if(this->data[i].name == name){
            return this->data[i];
        }
    }
    if(this->length == this->capacity){
        Customer* tempData =  new Customer[this->capacity*2];
        this->capacity *=2;
        for(int i = 0 ; i < this->length; i++){
            tempData[i] = this->data[i];
        }
        
        delete[] this->data;
        this->data = tempData;
    }
        this->data[this->length].books = 0;
        this->data[this->length].dice = 0;
        this->data[this->length].figures  = 0;
        this->data[this->length].towers = 0;
        this->data[this->length].name = name; 
        this->length++;
    return this->data[this->length-1];
    }
 
	


bool CustomerDB::isMember(UTString name) { 
	for(int i = 0;i < this->length; i ++){
        if (this->data[i].name == name){
            return true;
        }
    }
    return false; 
}
