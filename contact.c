/*
Project: Address Book
Author: Shashank
Batch ID: 25040_10
Date: 02 February 2026
Description: A simple address book program to Create, Search, Edit, Delete, List and save contacts in .txt or .csv format.
*/  
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "contact.h"
#include "file.h"
#include "populate.h"
#include <ctype.h>
int ind[100];
int validation_name(char *name)
{
    int i=0;
    int digitcount=0;
    //int res =strlen(name);
    if(strlen(name)<4)
    {
      printf("Name must contain atleast four Characters, ");
      return 0;
    }
    if(!isalpha(name[0]))
    {
      printf("1st character in a name can not be digit, ");
      return 0;// checking 1st character is alphabet or not
    }
    for(i=0;name[i]!='\0';i++)
    {
        if(digitcount)
        {
            if(!isdigit(name[i])) // checking only for digit at the end
            {
              printf("Name should not contain digits in between, ");
              return 0;
            }
        }
        else
        {
           if((isalpha(name[i]))||name[i] == ' ')
            continue;// valid name

            else if(isdigit(name[i])) //chechking for a digit
             digitcount =1;

            else
            {
              printf("Name should not contain any special character, ");
              return 0; // found invalid character
            }
        }
    }
    return 1;
}
int validation_phone_no( const char*phone,AddressBook *addressBook)
{
    int length =strlen(phone);
    if(length!=10) //checking phone number length  is 10 or not
    {
      printf("Please enter 10 digit number, ");
      return 0;
    }

    if(phone[0]< '6') //checking 1st digit is in the range of 6 to 9 .
    {
      printf("1st Digit must be in the range of 6 - 9, ");
      return 0;
    }

    for(int i =0;i<length;i++)
    {
      if(!isdigit(phone[i]))    // checking for digits or nor 
      {
        printf("Phone number should only contain digits, Any other character or symbol is not allowed, ");
        return 0;
      }
    }
    
      for (int i = 0; i <addressBook->contactCount; i++) // Checking for unqiness or duplicate number.
      {  
        if (strcmp(phone, addressBook->contacts[i].phone) == 0)
        {
            printf("Phone number is already exits, ");
            return 0;   // NOT unique (duplicate found)
        }
      }
    return 1; // unique
}   
int validation_email(const char *email,AddressBook *addressBook)
{
    int at_count=0,dot_count=0;
    int pos = 0,position =0,i=0;
    int length = strlen(email);

    if(length<7) // checking email id length is minimum 7 or not.
    {
      printf("Email id must contain minimum of 7 characters, ");
     return 0;
    }

    if((strcmp(email + length-4,".com" )!=0)) //verifing only .com extension is allowed.
    {
      printf("Email ID must end with .com only, ");
      return 0;
    }
    while(email[i]!='\0')
    {
        if((islower(email[i])) || isdigit(email[i])) //Email id can contain only digit and alphabets.
        {
            i++;
            continue;
        }
        else if(email[i]=='@')
        {
          at_count++;
          pos=i;
        }
        else if(email[i]=='.')
        {
          dot_count++;
          position=i;
        }
        else // checking only  @ and . is present
        {
         printf("Only lowercase ,@ and .is allowed in Your Email ID, ");
         return 0;
        }
      i++;
    }
    if(at_count!=1 ) // atmost only 1 @ can be present
    {
        printf("Your Email ID must contain atmost one  @ symbol, ");
        return 0;
    }
    if(pos>=length-5) // verifing that @ is present before .com only.
    {
      printf("Your Email ID do not have Domain name, ");
      return 0;
    }
    if(dot_count!=1 ) // atmost only 1 @ can be present
    {
        printf("Your Email ID must contain excatly one . symbol, ");
        return 0;
    }
    if(position < pos) // verifing that .is present after domain name .com only.
    {
      printf("Your Email ID can have . only after Domain name, ");
      return 0;
    }
    for(i=pos+1;i<=position;i++)
    {
      if(isdigit(email[i]))
      {
      printf("Domain name should not contain digits, ");
      return 0;
      }
    }
     for (int i = 0; i <addressBook->contactCount; i++)  // Checking for duplicate Email ID.
      {  
        if (strcmp(email, addressBook->contacts[i].email) == 0)
        {
           printf("Emai ID is already exits, ");
            return 0;   // NOT unique (duplicate found)
        }
      }
     
    return 1;
}

void listContacts(AddressBook *addressBook) 
{
    // Sorting contacts based on the chosen criteria
    if(addressBook->contactCount==0)
    {
      printf("There is no contact details Found to List\n");
      return ;
    }
    printf("\033[35m1.Sort contacts by Name\n2.Sort contacts by Phone Number\n3.Sort contacts by Email Id\n4.To list without Sorting\033[0m\nEnter Choice: ");
    int choice;
    scanf("%d", &choice);
    switch (choice)
    {
    
    // Sorting by name    
    case 1:
    {
        for (int i = 0; i < addressBook->contactCount - 1; i++)
        {
            for (int j = 0; j < addressBook->contactCount - i - 1; j++)
            {
                if (strcmp(addressBook->contacts[j].name, addressBook->contacts[j + 1].name) > 0 )
                {
                    Contact temp = addressBook->contacts[j];
                    addressBook->contacts[j] = addressBook->contacts[j+1];
                    addressBook->contacts[j+1] = temp;


                }
                
            }
            
        }
        printf("--------------------------------------------------------------------------------\n");
        printf("|\033[31m %-3s\033[0m |\033[31m %-20s\033[0m |\033[31m %-15s\033[0m |\033[31m %-29s\033[0m|\n", "Sl.no", "Name", "Phone", "Email");
        printf("--------------------------------------------------------------------------------\n");

          for (int i = 0; i < addressBook->contactCount; i++)
        {
        printf("|\033[33m %-5d\033[0m |\033[32m %-20s\033[0m |\033[35m %-15s\033[0m |\033[36m %-29s\033[0m|\n", i + 1, addressBook->contacts[i].name, addressBook->contacts[i].phone, addressBook->contacts[i].email);
        }
         printf("--------------------------------------------------------------------------------\n");
    
        break;
    }

    // Sorting by phone
    case 2:
    {
        for (int i = 0; i < addressBook->contactCount - 1; i++)
        {
            for (int j = 0; j < addressBook->contactCount - i- 1; j++)
            {
                if (strcmp(addressBook->contacts[j].phone, addressBook->contacts[j + 1].phone) > 0 )
                {
                    Contact temp = addressBook->contacts[j];
                    addressBook->contacts[j] = addressBook->contacts[j + 1];
                    addressBook->contacts[j + 1] = temp;

                }
                
            }
            
        }

        printf("--------------------------------------------------------------------------------\n");
        printf("|\033[31m %-3s\033[0m |\033[31m %-20s\033[0m |\033[31m %-15s\033[0m |\033[31m %-29s\033[0m|\n", "Sl.no", "Name", "Phone", "Email");
        printf("--------------------------------------------------------------------------------\n");

          for (int i = 0; i < addressBook->contactCount; i++)
        {
        printf("|\033[33m %-5d\033[0m |\033[32m %-20s\033[0m |\033[35m %-15s\033[0m |\033[36m %-29s\033[0m|\n", i + 1, addressBook->contacts[i].name, addressBook->contacts[i].phone, addressBook->contacts[i].email);
        }
         printf("--------------------------------------------------------------------------------\n");
    
        break;

    }

    // Sorting by email
    case 3:
    {
        for (int i = 0; i < addressBook->contactCount - 1; i++)
        {
            for (int j = 0; j < addressBook->contactCount - i-1; j++)
            {
                if (strcmp(addressBook->contacts[j].email, addressBook->contacts[j + 1].email) > 0 )
                {
                    Contact temp = addressBook->contacts[j];
                    addressBook->contacts[j] = addressBook->contacts[j + 1];
                    addressBook->contacts[j + 1] = temp;

                }
                
            }
            
        }
        

        printf("--------------------------------------------------------------------------------\n");
        printf("|\033[31m %-3s\033[0m |\033[31m %-20s\033[0m |\033[31m %-15s\033[0m |\033[31m %-29s\033[0m|\n", "Sl.no", "Name", "Phone", "Email");
        printf("--------------------------------------------------------------------------------\n");

          for (int i = 0; i < addressBook->contactCount; i++)
        {
        printf("|\033[33m %-5d\033[0m |\033[32m %-20s\033[0m |\033[35m %-15s\033[0m |\033[36m %-29s\033[0m|\n", i + 1, addressBook->contacts[i].name, addressBook->contacts[i].phone, addressBook->contacts[i].email);
        }
         printf("--------------------------------------------------------------------------------\n");
    
        break;
    case 4:
        printf("--------------------------------------------------------------------------------\n");
        printf("|\033[31m %-3s\033[0m |\033[31m %-20s\033[0m |\033[31m %-15s\033[0m |\033[31m %-29s\033[0m|\n", "Sl.no", "Name", "Phone", "Email");
        printf("--------------------------------------------------------------------------------\n");

          for (int i = 0; i < addressBook->contactCount; i++)
        {
        printf("|\033[33m %-5d\033[0m |\033[32m %-20s\033[0m |\033[35m %-15s\033[0m |\033[36m %-29s\033[0m|\n", i + 1, addressBook->contacts[i].name, addressBook->contacts[i].phone, addressBook->contacts[i].email);
        }
         printf("--------------------------------------------------------------------------------\n");
        break;

    }
   

    default:
    {
        printf("Invalid input, try again");
        break;
    }

    }   
}

void initialize(AddressBook *addressBook) {
    addressBook->contactCount = 0;
    //populateAddressBook(addressBook);
    
   // Load contacts from file during initialization (After files)
    loadContactsFromFile(addressBook);
}

// void saveAndExit(AddressBook *addressBook) {
//     saveContactsToFile(addressBook); // Save contacts to file
//     exit(EXIT_SUCCESS); // Exit the program
// }


void createContact(AddressBook *addressBook)
{
	/* Define the logic to create a Contacts */
    char names[50];
    char phones[15];
    char emails[100];
    // validating name
    
    for(int attempt=1;attempt<=5;attempt++)
    { 
       printf("Enter Name\n");
       scanf(" %[^\n]",names);

         int res  = validation_name(names);

        if(res)// if the entered name is valid
            break;
        else // The entered name is not Valid
        {
            if(attempt<=4)
              printf("\033[31mInvalid Name, try again! %d number of attempt left\033[0m\n",5-attempt);
        }  
        if(attempt==5) // maximum attempt or maximum limit to create contact name is reached.
        {
          printf("\033[31mToo many invalid attempets, failed to create contact!\033[0m\n");
          return;
        }
    }
    // Validating Phone number
     int attempt1 = 0;
     while(attempt1<5)
     {
            attempt1++;

         printf("Enter Phone number\n");
         scanf(" %[^\n]",phones);
        int res1 = validation_phone_no(phones,addressBook);

        if(res1)// if the entered Phone number is valid
             break;
        else //The entered Phone number is not Valid
          {
             if(attempt1<=4)
               printf("\033[31mInvalid Phone Number, try again! %d number of attempt left\033[0m\n",5-attempt1);
          }
        if(attempt1==5) // maximum attempt or maximum limit to create Phone number is reached.
          {
            printf("\033[31mToo many invalid attempets, failed to create contact!\033[0m\n");
            return;
          }       
     }

     // validating Email ID
     int attempt2 = 0;
     while(attempt2<5)
     {
         printf("Enter Email Id\n");
         scanf(" %[^\n]",emails);

        if(validation_email(emails,addressBook)) // Enetred Email ID is valid.
         break;
        else //The entered Email ID is not Valid
        {
            attempt2++;
            if(attempt2<=4)
             printf("\033[31mInvalid Email ID,try again! %d number of attempt left.\033[0m\n",5-attempt2);
        }
        
        if(attempt2==5) // maximum attempt or maximum limit to create Email ID is reached.
          {
            printf("\033[31mToo many invalid attempets, failed to create contact!\033[0m\n");
            return;
          }  
      }
         
        strcpy(addressBook->contacts[addressBook->contactCount].name,names);    // copying the values to original array od structures.
        strcpy(addressBook->contacts[addressBook->contactCount].phone,phones);
        strcpy(addressBook->contacts[addressBook->contactCount].email,emails);
     
         addressBook->contactCount++; // incrementing contact count. 
         printf("\U0001F600\033[32m Contact created sucessfully!\033[0m\U0001F680\n");
}

int searchContact(AddressBook *addressBook) 
{
    /* Define the logic for search */
    char names[50];
    char phones[15];
    char emails[100];
    int choice,j=0;
    printf("\033[32m1. Search Contact by name\n");
    printf("2. Search Contact by Phone number\n");
    printf("3. Search Contact by Email Id\n");
    printf("4. Exit\033[0m\n");
    printf("Enter your choice: ");
    scanf("%d",&choice);
    int count = 0;
    if(addressBook->contactCount==0)
    {
      printf("\033[31mNo contact details are found to Serach!\033[0m\n");
      return 0;
    }
    switch(choice)
    {
       case 1:
              //Searching based on Name.
               
            for(int attempt=1;attempt<=5;attempt++)
             { 
                printf("Enter Name\n");
                scanf(" %[^\n]",names);

                int res  = validation_name(names);

               if(res)// if the entered name is valid
                break;
               else // The entered name is not Valid
                  {
                     printf("Invalid Name, try again!\n");
                     return 0;
                  }  
              }
              {
                  printf("--------------------------------------------------------------------------------\n");
                  printf("|\033[31m %-3s\033[0m |\033[31m %-20s\033[0m |\033[31m %-15s\033[0m |\033[31m %-29s\033[0m|\n", "Sl.no", "Name", "Phone", "Email");
                  printf("--------------------------------------------------------------------------------\n");
              }
            
            for(int i=0;i<addressBook->contactCount;i++)
            {
              if(strcmp(names,addressBook->contacts[i].name)==0) //comparing entered name with names present in array of structure
              {
                   count++;
                  printf("|\033[33m %-5d\033[0m |\033[32m %-20s\033[0m |\033[35m %-15s\033[0m |\033[36m %-29s\033[0m|\n",count, addressBook->contacts[i].name, addressBook->contacts[i].phone, addressBook->contacts[i].email);
                  printf("--------------------------------------------------------------------------------\n");                  //printing contact details
                    ind[j] = i;
                    j++;
              }
            }
             if(count == 0) /// if contact entered is not matching with existing array of structure.
              {
               printf("\033[31mNo match found to Display the details,try again!\033[0m\n");
                return 0;
              }
            break;
      case 2:
            //Searching based on Phone number. 

           printf("Enter Phone Number\n");
           scanf(" %[^\n]",phones);

                  printf("--------------------------------------------------------------------------------\n");
                  printf("|\033[31m %-3s\033[0m |\033[31m %-20s\033[0m |\033[31m %-15s\033[0m |\033[31m %-29s\033[0m|\n", "Sl.no", "Name", "Phone", "Email");
                  printf("--------------------------------------------------------------------------------\n");
           
          for(int i=0;i<addressBook->contactCount;i++)
            {
              if(strcmp(phones,addressBook->contacts[i].phone)==0) //comparing entered phone number with phone number present in array of structure
              {
                   count++;
                  printf("|\033[33m %-5d\033[0m |\033[32m %-20s\033[0m |\033[35m %-15s\033[0m |\033[36m %-29s\033[0m|\n",count, addressBook->contacts[i].name, addressBook->contacts[i].phone, addressBook->contacts[i].email);
                  printf("--------------------------------------------------------------------------------\n");   //printing contact detail 
                    ind[j] = i;
                    j++; 
              }
            }
              if(count == 0) // if contact entered is not matching with existing array of structure.
              {
               printf("\033[31mNo match found to Display the detail try again!\033[0m\n");
                return 0;
              }
          break;
      case 3: //Searching based on Email ID.
           printf("Enter Email Id\n"); 
           scanf(" %[^\n]",emails);
                  printf("--------------------------------------------------------------------------------\n");
                  printf("|\033[31m %-3s\033[0m |\033[31m %-20s\033[0m |\033[31m %-15s\033[0m |\033[31m %-29s\033[0m|\n", "Sl.no", "Name", "Phone", "Email");
                  printf("--------------------------------------------------------------------------------\n");
            for(int i=0;i<addressBook->contactCount;i++) 
            {
              if(strcmp(emails,addressBook->contacts[i].email)==0)//comparing entered phone number with phone number present in array of structure
              {
                   count++;
                  printf("|\033[33m %-5d\033[0m |\033[32m %-20s\033[0m |\033[35m %-15s\033[0m |\033[36m %-29s\033[0m|\n",count, addressBook->contacts[i].name, addressBook->contacts[i].phone, addressBook->contacts[i].email);
                  printf("--------------------------------------------------------------------------------\n"); //printing contact details
                    ind[j] = i;
                    j++;           
              }
            }
            if(count ==0 )/// if contact entered is not matching with existing array of structure.
              {
                printf("\033[31mNo match found to Display the detail try again!\033[0m\n");
                return 0;
              }
           break;
      case 4 : //exit option
          printf("Exiting...\n");
          break;
      default:
      printf("\033[31mInvalid choice. Please try again.\033[0m\n");
   }
  return count;
  
}
int editContact(AddressBook *addressBook)
{
	/* Define the logic for Editcontact */
    char names[50];
    char phones[15];
    char emails[100];
    int choice,sl;
    int match = searchContact(addressBook);

    if(match==0)
    {
      return 0;
    }
    
    printf("\nEnter SL.no of contact to delete: ");
    scanf("%d", &sl);
    if(sl<1 || sl>match)
    {
      printf("\033[31mInvalid SL.no entered\033[0m\n");
      return 0;
    }
    
    printf("\033[36m1. Edit Contact by Name\n");
    printf("2. Edit Contact by Phone Number\n");
    printf("3. Edit Contact by Email Id\n");
    printf("4. Exit\033[0m\n");

    printf("Enter your choice: ");
    scanf("%d",&choice);
    int i=0,count = 0;
    switch(choice)
    {
    case 1:
       //edit by name 
       for(int i=0;i<5;i++)
       {
          printf("Enter New name\n"); // asking user to enter new name.
          scanf(" %[^\n]",names);
           if(validation_name(names)) // validating the name
            {
              strcpy(addressBook->contacts[ind[sl-1]].name,names); // updating new name.
              break;
            }
           else
             {
               printf("\033[35mEntered Name is Invalid,try again!\033[0m\n");//if validation is failed promting to enter valid name
             }
          }
        if(count)
        printf("\033[35mName is updated Successfully!\033[0m\n");
        else
        printf("\033[31mFailed to update contact detail!033[0m\n");

        break;
    case 2:
      // edit by phone number. 
       for(int i=0;i<5;i++) 
        { 
           printf("Enter New Phone Number\n"); // prompting user to enter new contact number
           scanf(" %[^\n]",phones);
           if( validation_phone_no(phones,addressBook)) // validating phone numner
             {
               strcpy(addressBook->contacts[ind[sl-1]].phone,phones); // updating new phone number
               break;
             }
            else
             {
               printf("\033[35mEntered Phone Number is Invalid ,try again!\033[0m\n");//if validation is failed promting to enter valid  phone number
             }
        }
       printf("\033[35mPhone Number is updated Successfully!\033[0m\n");
        break;
    case 3:
      // edit by email id
      for(int i=0;i<5;i++)
       {
          printf("Enter New Email Id\n"); // Asking user to enter new email id
          scanf(" %[^\n]",emails);
          if(validation_email(emails,addressBook)) // validaton of email id
            {
              strcpy(addressBook->contacts[ind[sl-1]].email,emails); // updating new email id
              break;
            }
           else
            {
               printf("\033[35mEntered Email Id is Invalid ,try again!\033[0m\n");//if validation is failed promting to enter valid email
            }
       }
       printf("\033[35m Email Id is updated Successfully!\033[0m\n");
        break;
    case 4: //exit option
         printf("Exiting...\n");
         break;
    default:
     printf("Invalid choice. Please try again.\n");
   }
  
}
int deleteContact(AddressBook *addressBook)
{
    int choice, sl;
    char confirm;

    /* Show matching records */
    int match =searchContact(addressBook);
    if(match==0)
    {
      return 0;
    }

    printf("\nEnter SL.no of contact to delete: ");
    scanf("%d", &sl);
    if(sl<1 || sl>match)
    {
      printf("\033[35mInvalid Sl.no entered\033[0m\n");
      return 0;
    }

    int index = ind[sl - 1];   // actual index in contacts array
    
    printf("\033[34mAre you sure you want to delete this contact? (y/n): \033[0m");
    scanf(" %c", &confirm);

    if (confirm != 'y' && confirm != 'Y')
    {
        printf("\033[33mDelete cancelled.\033[0m\n");
        return 0;
    }

    //Shift contacts  or Replace contacts
    for (int i = index; i < addressBook->contactCount-1 ; i++)
    {
        addressBook->contacts[i] = addressBook->contacts[i + 1];
    }

    addressBook->contactCount--;

    printf("\033[32mContact deleted successfully!\033[0m\n");
}
