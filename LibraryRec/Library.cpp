#include "LibFuncs.h"
#include <vector>
#include <thread>
# include <csignal>
#include <csignal>
#include <iostream>
#include <signal.h>

// std::this_thread::sleep_for(std::chrono::milliseconds(100));
// do not forget to include <thread> and <chrono> for the above to work

namespace{
	volatile std::sig_atomic_t stop = 0; // flag var
}
void keyboardInterruptHandler(int signal) {
	if (signal == SIGINT){
		stop = 1;
	};
}

int main() {
	std::signal(SIGINT, keyboardInterruptHandler); //init keyboardInterruptHandler
	std::vector<BookDetails> libraryRecords; // 
	libraryRecords.reserve(100); // reserve for 100 books
	std::vector<std::string> titles = {"Gatsby", "Mockingbird", "1984"};
	std::vector<std::string> authors = {"Fitzgerald", "Lee", "Orwell"};
	std::vector<int> years = {1925, 1960, 1949};
	std::vector<int> counts = {3, 2, 5};

	for (int i = 0; i < static_cast<int>(titles.size()); ++i) {
		BookDetails book; 
		book.Book = titles[i];
		book.Author = authors[i];
		book.Year = years[i];
		book.Count = counts[i];
		libraryRecords.push_back(book);
	}

	while (!stop) {
		std::cout << "\nLibrary Management System\n";
		std::cout << "1. Lend a Book\n";
		std::cout << "2. Return a Book\n";
		std::cout << "3. Check Available Copies\n";
		std::cout << "4. Exit (^C also optional)\n ";
		std::cout << "Enter your choice: ";
		int choice;
		std::cin >> choice;

		if (choice == 4) {
			break; 
		}

		else if (choice < 1 || choice > 4) {
			std::cout << "Invalid choice. Please try again." << std::endl;
			continue;
		}

		else if (choice == 1) {
			std::cout << "Lending Active" << std::endl;
			std::cout<<"1. Gatsby"<<"\n"
				<< "2. Mockingbird" << "\n"
				<< "3. 1984" << "\n";
			std::cout << "Enter the book number to lend:";
			int choice;
			std::cin >> choice; // todo: fix garbage variable bug after ^C
			
			if (choice < 1 || choice > static_cast<int>(titles.size())) { //this 
				std::cout << "Invalid choice. Please try again." << std::endl;
				continue;
			}
			
			else if (choice >= 1 && choice <= static_cast<int>(titles.size())) {

				std::cin.ignore(1000, '\n'); //ignore newline from bad formatting in the input 

				std::string borrowerName;
				std::cout << "Enter borrower's name: ";
				std::getline(std::cin, borrowerName);

				// add libraryRecords vector as the first arg
				lendBook(libraryRecords, titles[choice - 1], borrowerName); //gg
			}

			else {
				std::cout << "Invalid choice. Please try again." << std::endl;
			}
		}

		else if (choice == 2) { // this 
			std::cout << "Returning Active" << std::endl;
			std::cout << "Enter the book title to return: ";
			std::string bookTitle;
			std::cin.ignore(1000, '\n'); //ignore newline from bad formatting in the input 
			std::getline(std::cin, bookTitle);

			std::cout << "Enter borrower's name: ";
			std::string borrowerName;
			std::getline(std::cin, borrowerName);

			std::cout << "Enter return date (YYYY-MM-DD): ";
			std::string returnDate;
			std::getline(std::cin, returnDate);

			returnBook(libraryRecords, bookTitle, borrowerName, returnDate);
		}

		else if (choice == 3) {
			std::cout << "Checking Available Copies" << std::endl;
			std::cout << "Enter the book title to check: ";
			std::string bookTitle;
			std::cin.ignore(1000, '\n'); //ignore newline from bad formatting in the input 
			std::getline(std::cin, bookTitle);

			int availableCopies = getAvailableCopies(libraryRecords, bookTitle);
			if (availableCopies > 0) {
				std::cout << "Available copies of \"" << bookTitle << "\": " << availableCopies << std::endl;
			} else {
				std::cout << "No copies available for \"" << bookTitle << "\"." << std::endl;
			}
		}
	}
	std::cout << "\nKeyboard interrupt" << std::endl;
	return 0;
}