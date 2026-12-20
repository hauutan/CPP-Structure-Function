#include <iostream>
#include <fstream>    // To read/write files
#include <string>
using namespace std;


const int NUM_PRODUCT = 100;			// max products


// Structure definition for the data fields of a product
struct Product {
    string name;
    int id;
    double price;
    int quantity;
};

// Function prototypes declarations, necessary as main() calls for functions before seeing their definitions
int readInventory(Product x[]);             	// Reads products from file, the function neeeds to return the count value for the "productss" struct variable array, so return type is "int", not "void"
void addProduct(Product x[], int &y);        	// Adds a new product into array
void displayAll(Product x[], int y);         	// Shows all products
void updateQuantity(Product x[], int y);     	// Updates a product's quantity
void writeInventory(Product x[], int y);     	// Writes products into file and save


///////////////////////////////////////////////////////////
// Main function of the program
///////////////////////////////////////////////////////////
int main() {
    Product productss[NUM_PRODUCT];  		// A variable "productss" is created under Product struct data type, array of productss also stored here
    int count  = 0;                		// Number of products currently in array
    int choice = 0;                    	// User's menu choice

    count = readInventory(productss);			//Loads the 'count' from readInventory() into 'count' in main(), bcoz readInventory() returns an int

    // do-while loop to have repeated choice of function
    do {
        cout << "\n===choose number for different options===\n";
        cout << "1. Add new product\n";
        cout << "2. Display all products\n";
        cout << "3. Update product quantity\n";
        cout << "4. Save changes and exit\n";
        cout << "Enter choice: ";
        cin >> choice;  // Get user to cin choice

        switch (choice) 						
			{
            case 1:
                addProduct(productss, count);  // Add a new product
                break;
            case 2:
                displayAll(productss, count);  // Show all products
                break;
            case 3:
                updateQuantity(productss, count);  // Update stock
                break;
            case 4:
                writeInventory(productss, count);  // Save changes before exiting
                cout << "Save changes and exit\n";
                break;
            default:
                cout << "Invalid choice. Try again.\n";
        	}
    	} while (choice != 4);  // Repeat if user yet to choose 4 to exit

    return 0;
}




///////////////////////////////////////////////////////////
// FUNCTION: readInventory()
// Purpose: Reads product data from the file "inventory.txt"
///////////////////////////////////////////////////////////

// === alternatives (change the count sirectly usiing reference "&" instead of returning an int back to the caller)
// void readInventory(Product productss[], int &count)

int readInventory(Product productss[])
{
    ifstream input ; 					// create ifstream object (key) (file handle) to open file
	input.open("inventory.txt");  		// Open file for reading
    int count = 0;						// local variable "count" creted ( =! "count" in the main() )

    if (input.fail()) 					// If file not found or can't open file
		{
	        cout << "No inventory file found. Starting fresh.\n";
	        return 0;  						// Return empty list
	    }

    // Read & store data from file into the productss array created in main() (even it's just used as a while-loop condition) until file ends
    while 	(getline(input, productss[count].name) &&
       		(input 	>> productss[count].id
              		>> productss[count].price
              		>> productss[count].quantity))
	{
    input.ignore();   			// clear newline before any new getline() to clear leftover \n in the buffer from the previous line
    count++;
	}

    input.close();  			// Must close file at the end, if not OS will think the program still using the file and doesn't release/unlock the file from the program
    return count;  				// Return number of data row read to main() (caller)
}


///////////////////////////////////////////////////////////
// FUNCTION: addProduct()
// Purpose: Let user add a new product and store it in array
///////////////////////////////////////////////////////////
// the function modifies the array and count directly, instead of returning something, so "void" is used

// === alternatives (instead of changing the count directly using reference"&", return an int back to caller )
// int addProduct(Product productss[], int count)
// {
//   getline(cin, productss[count].name);
//	 cin >> productss[count].id;
//   ....     ;
//   ....     ;
//    count++;
//    return count;
// }
//		( in main() )
// 	case 1:
//  count = addProduct(productss, count);
//  break;

void addProduct(Product productss[], int &count) 						// ampersand "&" needed because it needs to change the number of original count in main()  ("count" is passed by reference)
{
    if (count >= NUM_PRODUCT)
		{
	        cout << "Inventory full! Cannot add anymore products \n";
	        return;														// return to exit the function immediately bcoz there's no room
	    }

    Product p;  							// Temporary product variable to store input before pass back to the ori array in main()

    cin.ignore();   // VERY IMPORTANT: clear leftover newline before getline()

    // Get details from user
    cout << "Enter product name (can have spaces): ";
    getline(cin, p.name);

    cout << "Enter product ID: ";
    cin >> p.id;

    cout << "Enter price: ";
    cin >> p.price;

    cout << "Enter quantity: ";
    cin >> p.quantity;

    // Add new product to array
    productss[count++] = p;										// use the current value of count first, then add 1 to it (product[count] = p --> count = count + 1 )

    cout << "Product added successfully!" << endl ;
}


///////////////////////////////////////////////////////////
// FUNCTION: displayAll()
// Purpose: Show all products currently in the array
///////////////////////////////////////////////////////////

void displayAll(Product productss[], int count)
{
    cout << "\n--- Product List ---\n";

    if (count == 0)
		{
	        cout << "No products in inventory.\n";
	        return;
	    }

    for (int i = 0; i < count; i++)
		{
	        cout << "Name: " << productss[i].name <<endl ;
	        cout << "ID: " << productss[i].id
	             << ", Price: " << productss[i].price
	             << ", Quantity: " << productss[i].quantity << endl <<endl ;
	    }
}


///////////////////////////////////////////////////////////
// FUNCTION: updateQuantity()
// Purpose: Update the quantity of an existing product
///////////////////////////////////////////////////////////
// Arrays [] in C++ are automatically passed by reference, so even "void" return type is used , the actual arrays in main() is being worked on.

void updateQuantity(Product productss[], int count)
{
    int id, newQty;
    bool found = false;  							// declare the boolean (boolean to track if we found the product)

    cout << "Enter product ID to update: ";
    cin >> id;



    for (int i = 0; i < count; i++) {
        if (productss[i].id == id) {  				// if id match found
            cout << "Enter new quantity: ";
            cin >> newQty;
            productss[i].quantity = newQty;  		// Update quantity
            cout << "Quantity updated successfully!\n";
            found = true;
            break;
        }
    }

    if (found == false)								// if after a complete for-loop is ran, "found" still = false, then print fail message
        cout << "Product not found.\n";
}



///////////////////////////////////////////////////////////
// FUNCTION: writeInventory()
// Purpose: Saves (writes) all products from array into the file
///////////////////////////////////////////////////////////

void writeInventory(Product productss[], int count) {
    ofstream output ;
	output.open("inventory.txt");  			// Open file for writing, if no file in the beginning, running this will create the file

    // Write each product's info into file , for loop is chosen to use i to identify the array number
    for (int i = 0; i < count; i++)
	{
        output << productss[i].name << endl;
        output << productss[i].id << " "
               << productss[i].price << " "
               << productss[i].quantity << endl;
    }

    output.close();  // Close file to save properly
}


