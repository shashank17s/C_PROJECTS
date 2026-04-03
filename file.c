/*
Project: Address Book
Author: Shashank
Batch ID: 25040_10
Date: 02 February 2026
Description: A simple address book program to Create, Search, Edit, Delete, List and save contacts in .txt or .csv format.
*/  
#include <stdio.h>
#include<unistd.h>
#include "file.h"

void saveContactsToFile(AddressBook *addressBook) 
{
  FILE *fp;
  int i;
  if((fp=fopen("contacts.txt","w"))==NULL)//open file to write
  {
    fprintf(stderr,"File not found!\n"); //validating file
    return;
  }
  fprintf(fp,"#%d\n",addressBook->contactCount); //write total contactcount to filr

  for(i=0;i<addressBook->contactCount;i++) // Copying contact details to file
  {
    fprintf(fp,"%s,%s,%s\n",addressBook->contacts[i].name,     
        addressBook->contacts[i].phone,addressBook->contacts[i].email);
  }
  /*Svaing*/
   for(int a=0;a<=100;a++)
  {
    printf("Saving[");
    for(int j=0;j<a/2;j++)
    {
        
        printf("\U0001F680");
    }
    for(int j=0;j<100-a;j++)
    {
        printf(" ");
    }
    printf("]%d %%\r",a);

        fflush(stdout);
        usleep(80000);
        
    }
    printf("Contact details Saved Successfully![\n");
    fclose(fp);
}
  
void loadContactsFromFile(AddressBook *addressBook)
{
  FILE *fp;
  if((fp=fopen("contacts.txt","r"))==NULL)// oprn file to read
  {
    fprintf(stderr,"File not found!");//validating
    return;
  }
  fscanf(fp,"#%d\n",&(addressBook->contactCount));// reading total contactcount

  //Reading contact details from file
  // while((fscanf(fp,"%[^,],%[^,],%[^\n]\n",addressBook->contacts[addressBook->contactCount].name,
  //       addressBook->contacts[addressBook->contactCount].phone,addressBook->contacts[addressBook->contactCount].email))==3)
  // {
  //     (addressBook->contactCount)++;
  // }
  for(int i=0;i<addressBook->contactCount;i++)
  {
    fscanf(fp,"%[^,],%[^,],%[^\n]\n",addressBook->contacts[i].name,
        addressBook->contacts[i].phone,addressBook->contacts[i].email);

  }
 
  fclose(fp);
    
}
