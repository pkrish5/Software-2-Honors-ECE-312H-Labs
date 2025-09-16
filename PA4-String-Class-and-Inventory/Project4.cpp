// ECE 312(H) PA4
// Pranav Krishnan
// PK23377
// Spring 2025
// Speight 

#include "Invent.h"
#include "MyString.h"
#include <assert.h>
#include <stdio.h>

#define MAX_CUSTOMERS 1000
Customer customers[MAX_CUSTOMERS];
int num_customers = 0;

Customer Inventory;

/* you'll probably need several more global variables */
/* and of course, you have a few functions to write */


void reset(void) { 
    for(int i = 0 ; i <= num_customers; i++ ){
        if (customers[i].name.ptr != NULL) { 
            StringDestroy(&customers[i].name);
            customers[i].name.ptr = NULL;
        }
        
        customers[i].books = 0;
        customers[i].dice = 0;
        customers[i].figures = 0;
        customers[i].towers = 0;
    }
    num_customers = 0; 
 

    Inventory.books = 0;
    Inventory.dice = 0;
    Inventory.figures = 0;
    Inventory.towers = 0;




}

void processSummarize() {

    printf("There are %d Books %d Dice %d Figures and %d Towers in inventory\n", Inventory.books, Inventory.dice, Inventory.figures, Inventory.towers);
    printf("we have had a total of %d different customers\n", num_customers);
    int maxbook = 0;
    int maxdice = 0;
    int maxfigures = 0;
    int maxtowers = 0;
    String* maxbookname = NULL;
    String* maxdicename = NULL; 
    String* maxfigurename = NULL;
    String* maxtowername = NULL;

    for(int i = 0; i < num_customers; i ++){
    if (customers[i].books > maxbook) {
            maxbook = customers[i].books;
            maxbookname = &(customers[i].name);
        } 
        if (customers[i].dice > maxdice) {
            maxdice = customers[i].dice;
            maxdicename = &(customers[i].name);
            }
        if (customers[i].figures > maxfigures) {
            maxfigures = customers[i].figures;
            maxfigurename = &(customers[i].name);
            }
        if (customers[i].towers > maxtowers) {
            maxtowers = customers[i].towers;
            maxtowername = &(customers[i].name);
        }

    }
    if(maxbookname != NULL){
        StringPrint(maxbookname);
        printf(" has purchased the most Books (%d)\n", maxbook);
    } else {
        printf("no one has purchased any Books\n");
    }
    
    if(maxdicename != NULL){
        StringPrint(maxdicename);
        printf(" has purchased the most Dice (%d)\n", maxdice);
    } else {
        printf("no one has purchased any Dice\n");
    }
    if(maxfigurename != NULL){
        StringPrint(maxfigurename);
        printf(" has purchased the most Figures (%d)\n", maxfigures);
    } else {
        printf("no one has purchased any Figures\n");
    }
    if(maxtowername != NULL){
        StringPrint(maxtowername);
        printf(" has purchased the most Towers (%d)\n", maxtowers);
    } else {
        printf("no one has purchased any Towers\n");
    }
  
    
}
void freeItems(String* books, String* dice, String* figures, String* towers) {
    if (books->ptr != NULL) {
        StringDestroy(books);
        books->ptr = NULL;
    }
    if (dice->ptr != NULL) {
        StringDestroy(dice);
        dice->ptr = NULL;
    }
    if (figures->ptr != NULL) {
        StringDestroy(figures);
        figures->ptr = NULL;
    }
    if (towers->ptr != NULL) {
        StringDestroy(towers);
        towers->ptr = NULL;
    }
}
void processPurchase() {
    String books = StringCreate("Books");
    String dice = StringCreate("Dice");
    String figures = StringCreate("Figures");
    String towers = StringCreate("Towers");
    String Purchaser;
    String Item;
    int Amount;
    readString(&Purchaser);
    readString(&Item);
    readNum(&Amount);
    if (!StringIsEqualTo(&Item, &books) &&
    !StringIsEqualTo(&Item, &dice) &&
    !StringIsEqualTo(&Item, &figures) &&
    !StringIsEqualTo(&Item, &towers)) {
    
        printf("Sorry ");
        StringPrint(&Purchaser);
        printf(", we do not have ");
        StringPrint(&Item);
        printf(" in our database\n");
        StringDestroy(&Purchaser);
        Purchaser.ptr = NULL;
        StringDestroy(&Item);
        Item.ptr = NULL;
        freeItems(&books, &dice, &figures, &towers);

        return; 
    }
    if (Amount <= 0) {
        StringDestroy(&Purchaser);
        Purchaser.ptr = NULL;
        StringDestroy(&Item);
        Item.ptr = NULL;
        freeItems(&books, &dice, &figures, &towers);
        return;
    }
    if (num_customers >= MAX_CUSTOMERS) {
        printf("Max customers reached\n");
        StringDestroy(&Purchaser);
        Purchaser.ptr = NULL;
        StringDestroy(&Item);
        Item.ptr = NULL;
        freeItems(&books, &dice, &figures, &towers);
        return;
    }
    
    for (int i = 0; i < num_customers; i++) {
        if (StringIsEqualTo(&(customers[i].name), &Purchaser)) {
            
            if (StringIsEqualTo(&Item, &books)) {
                if (Amount > Inventory.books) {
                    printf("Sorry ");
                    StringPrint(&Purchaser);
                    printf(", we only have %d Books\n", Inventory.books);
                    StringDestroy(&Purchaser);
                    Purchaser.ptr = NULL;
                    StringDestroy(&Item);
                    Item.ptr = NULL;
                    freeItems(&books, &dice, &figures, &towers);
                    return;
                    }
                customers[i].books += Amount;
                Inventory.books -= Amount;
                StringDestroy(&Purchaser);
                Purchaser.ptr = NULL;
                StringDestroy(&Item);
                Item.ptr = NULL;
                freeItems(&books, &dice, &figures, &towers);
                return;
            } else if (StringIsEqualTo(&Item, &dice)) {
                if (Amount > Inventory.dice) {
                    printf("Sorry ");
                    StringPrint(&Purchaser);
                    printf(", we only have %d Dice\n", Inventory.dice);
                    StringDestroy(&Purchaser);
                    Purchaser.ptr = NULL;

                    StringDestroy(&Item);
                    Item.ptr = NULL;
                    freeItems(&books, &dice, &figures, &towers);
                    return;
                    }
                customers[i].dice += Amount;
                Inventory.dice -= Amount;
                StringDestroy(&Purchaser);
                Purchaser.ptr = NULL;
                StringDestroy(&Item);
                Item.ptr = NULL;
                freeItems(&books, &dice, &figures, &towers);
                return;
            } else if (StringIsEqualTo(&Item, &figures)) {
                if (Amount > Inventory.figures) {
                    printf("Sorry ");
                    StringPrint(&Purchaser);
                    printf(", we only have %d Figures\n", Inventory.figures);
                    StringDestroy(&Purchaser);
                    Purchaser.ptr = NULL;

                    StringDestroy(&Item);
                    Item.ptr = NULL;
                    freeItems(&books, &dice, &figures, &towers);
                    return;
                }
                customers[i].figures += Amount;
                Inventory.figures -= Amount;
                StringDestroy(&Purchaser);
                Purchaser.ptr = NULL;
                StringDestroy(&Item);
                Item.ptr = NULL;
                freeItems(&books, &dice, &figures, &towers);
                return;
            } else if (StringIsEqualTo(&Item, &towers)) {
                if (Amount > Inventory.towers) {
                    printf("Sorry ");
                    StringPrint(&Purchaser);
                    printf(", we only have %d Towers\n", Inventory.towers);
                    StringDestroy(&Purchaser);
                    Purchaser.ptr = NULL;
                    StringDestroy(&Item);
                    Item.ptr = NULL;
                    freeItems(&books, &dice, &figures, &towers);
                    return;
                    }
                customers[i].towers += Amount;
                Inventory.towers -= Amount;
                StringDestroy(&Purchaser);
                Purchaser.ptr = NULL;
                StringDestroy(&Item);
                Item.ptr = NULL;
                freeItems(&books, &dice, &figures, &towers);
                return;
            } else {
                printf("Sorry ");
                StringPrint(&Purchaser);
                printf(", we do not have ");
                StringPrint(&Item);
                printf(" in our database\n");
                 StringDestroy(&Purchaser);
                Purchaser.ptr = NULL;
                StringDestroy(&Item);
                Item.ptr = NULL;
                return; 
            }
            StringDestroy(&Purchaser);
            Purchaser.ptr = NULL;
            StringDestroy(&Item);
            Item.ptr = NULL;
            freeItems(&books, &dice, &figures, &towers);
            return;
        }
   
    }
    if (num_customers < MAX_CUSTOMERS) { 
        if (customers[num_customers].name.ptr != NULL) {
            StringDestroy(&(customers[num_customers].name));
        }
    }
    customers[num_customers].name = StringDup(&Purchaser);
    

    num_customers++;
    customers[num_customers-1].books = 0;
    customers[num_customers-1].dice = 0;
    customers[num_customers-1].figures = 0;
    customers[num_customers-1].towers = 0;
    
    if (StringIsEqualTo(&Item, &books)) {
        if (Amount > Inventory.books) {
                printf("Sorry ");
                StringPrint(&Purchaser);
                printf(", we only have %d Books\n", Inventory.books);
                StringDestroy(&Purchaser);
                Purchaser.ptr = NULL;
                StringDestroy(&Item);
                Item.ptr = NULL;
                freeItems(&books, &dice, &figures, &towers);
                return;
            }
        customers[num_customers- 1].books = Amount;
        Inventory.books -= Amount;
    } else if (StringIsEqualTo(&Item, &dice)) {
        if (Amount > Inventory.dice) {
                printf("Sorry ");
                StringPrint(&Purchaser);
                printf(", we only have %d Dice\n", Inventory.dice);
                StringDestroy(&Purchaser);
                Purchaser.ptr = NULL;
                StringDestroy(&Item);
                Item.ptr = NULL;
                freeItems(&books, &dice, &figures, &towers);
                num_customers--;
                return;
            }
        customers[num_customers -1].dice = Amount;
        Inventory.dice -= Amount;
    } else if (StringIsEqualTo(&Item, &figures)) {
        if (Amount > Inventory.figures) {
                printf("Sorry ");
                StringPrint(&Purchaser);
                printf(", we only have %d Figures\n", Inventory.figures);
                StringDestroy(&Purchaser);
                Purchaser.ptr = NULL;
                StringDestroy(&Item);
                Item.ptr = NULL;
                freeItems(&books, &dice, &figures, &towers);
                num_customers--;
                return;
            }        
        customers[num_customers -1 ].figures = Amount;
        Inventory.figures -= Amount;
    } else if (StringIsEqualTo(&Item, &towers)) {
            if (Amount > Inventory.towers) {
                printf("Sorry ");
                StringPrint(&Purchaser);
                printf(", we only have %d Towers\n", Inventory.towers);
                StringDestroy(&Purchaser);
                Purchaser.ptr = NULL;
                StringDestroy(&Item);
                Item.ptr = NULL;
                freeItems(&books, &dice, &figures, &towers);
                num_customers--;
                return;
            }
        customers[num_customers -1].towers = Amount;
        Inventory.towers -= Amount;
    } 
        

    
    StringDestroy(&Purchaser);
    Purchaser.ptr = NULL;
    StringDestroy(&Item);
    Item.ptr = NULL;
    freeItems(&books, &dice, &figures, &towers);
}


void processReturn() {
    String books = StringCreate("Books");
    String dice = StringCreate("Dice");
    String figures = StringCreate("Figures");
    String towers = StringCreate("Towers");
    String Purchaser;
    String Item;
    int Amount;
    readString(&Purchaser);
    readString(&Item);
    readNum(&Amount);
    if(Amount <= 0){
        StringDestroy(&Purchaser);
        Purchaser.ptr = NULL;

        StringDestroy(&Item);
        Item.ptr = NULL;
        freeItems(&books, &dice, &figures, &towers);
        return;
    }
    if (!StringIsEqualTo(&Item, &books) && !StringIsEqualTo(&Item, &dice) &&
    !StringIsEqualTo(&Item, &figures) && !StringIsEqualTo(&Item, &towers)) {
        printf("Sorry ");
        StringPrint(&Purchaser);
        printf(", we do not have ");
        StringPrint(&Item);
        StringDestroy(&Purchaser);
        Purchaser.ptr = NULL;
        StringDestroy(&Item);
        Item.ptr = NULL;
        freeItems(&books, &dice, &figures, &towers);
        return;
        }
    if (num_customers == 0) {
        printf("Return Not Possible\n");
        StringDestroy(&Purchaser);
        Purchaser.ptr = NULL;

        StringDestroy(&Item);
        Item.ptr = NULL;
        freeItems(&books, &dice, &figures, &towers);
        return;
    }
    for(int i = 0 ; i < num_customers; i++ ){
         if (!StringIsEqualTo(&Item, &books) && !StringIsEqualTo(&Item, &dice) &&
                !StringIsEqualTo(&Item, &figures) && !StringIsEqualTo(&Item, &towers)) {
                    printf("Sorry ");
                    StringPrint(&(customers[i].name));
                    printf(", we do not have ");
                    StringPrint(&(Item));
                    printf("in our database\n");
                    StringDestroy(&Purchaser);
                    Purchaser.ptr = NULL;
                    StringDestroy(&Item);
                    Item.ptr = NULL;
                    freeItems(&books, &dice, &figures, &towers);
                    return;
                }
        if(StringIsEqualTo(&(customers[i].name), &Purchaser )){
            if (StringIsEqualTo(&Item, &books)) {
                if(customers[i].books >= Amount){
                customers[i].books -= Amount;
                Inventory.books += Amount;
            } else {
                StringPrint(&(customers[i].name));
                printf(", you do not have %d Books\n", Amount);

            }
            } else if (StringIsEqualTo(&Item, &dice)) {
                if(customers[i].dice >= Amount){
                customers[i].dice -= Amount;
                Inventory.dice += Amount;
                } else {
                StringPrint(&(Purchaser));
                printf(", you do not have %d Dice\n", Amount);

            }
            } else if (StringIsEqualTo(&Item, &figures)) {
                if(customers[i].figures >= Amount){
                customers[i].figures -= Amount;
                Inventory.figures += Amount;
                } else {
                StringPrint(&(customers[i].name));
                printf(", you do not have %d Figures\n", Amount);
            }
            } else if (StringIsEqualTo(&Item, &towers)) {
                if(customers[i].towers >= Amount){
                customers[i].towers -= Amount;
                Inventory.towers += Amount;
                } else {
                    StringPrint(&(customers[i].name));
                    printf(", you do not have %d Towers\n", Amount);
                }
            }
            freeItems(&books, &dice, &figures, &towers);
            StringDestroy(&Purchaser);
            Purchaser.ptr = NULL;

            StringDestroy(&Item);
            Item.ptr = NULL;
            return;
            
        } 
        if(i == num_customers-1){
            printf("Sorry ");
            StringPrint(&Purchaser);
            printf(", we do not have you in our database\n");
            StringDestroy(&Purchaser);
            Purchaser.ptr = NULL;
            StringDestroy(&Item);
            Item.ptr = NULL;
            freeItems(&books, &dice, &figures, &towers);
            return;
        }
   
    }
            StringDestroy(&Purchaser);
            Purchaser.ptr = NULL;

            StringDestroy(&Item);
            Item.ptr = NULL;
            freeItems(&books, &dice, &figures, &towers);
}



void processInventory() {
    String books = StringCreate("Books");
    String dice = StringCreate("Dice");
    String figures = StringCreate("Figures");
    String towers = StringCreate("Towers");
    String Item;
    int Amount;
    readString(&Item);
    readNum(&Amount);

    if (Amount <= 0 || Item.ptr == NULL) {
        StringDestroy(&Item);
        Item.ptr = NULL;
        freeItems(&books, &dice, &figures, &towers);
        return;
    }

    if (StringIsEqualTo(&Item, &books)) {
        Inventory.books += Amount;
    } else if (StringIsEqualTo(&Item, &dice)) {
        Inventory.dice += Amount;
    } else if (StringIsEqualTo(&Item, &figures)) {
        Inventory.figures += Amount;
    } else if (StringIsEqualTo(&Item, &towers)) {
        Inventory.towers += Amount;
    } else {
        printf("Not a Valid Item\n");
    }

    StringDestroy(&Item);
    Item.ptr = NULL;
    freeItems(&books, &dice, &figures, &towers);
}

