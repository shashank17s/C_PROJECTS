/*
Project: Address Book
Author: Shashank
Batch ID: 25040_10
Date: 02 February 2026
Description: A simple address book program to Create, Search, Edit, Delete, List and save contacts in .txt or .csv format.
*/  
#ifndef FILE_H
#define FILE_H

#include "contact.h"

void saveContactsToFile(AddressBook *addressBook);
void loadContactsFromFile(AddressBook *addressBook);

#endif
