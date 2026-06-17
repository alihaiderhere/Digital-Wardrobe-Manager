#include <iostream>
#include <fstream>
#include <string>
#include <cstdlib>
#include <ctime> 

using namespace std;

//                    CONSTANTS   

const int MAX_ITEMS = 100;

//                   GLOBAL ARRAYS   
          
string tops[MAX_ITEMS], bottoms[MAX_ITEMS], footwear[MAX_ITEMS], outerwear[MAX_ITEMS];
int topCount = 0, bottomCount = 0, footwearCount = 0, outerwearCount = 0;

//                 FUNCTION DECLARATIONS

void loadData();
void saveData();
void addClothes();
void removeClothes();
void showWardrobe();
string getWeather();
void outfitInteraction(string weather);
int randomIndex(int count);

//                    FILE HANDLING 

void loadCategory(string fileName, string arr[], int &count) {
    ifstream file(fileName.c_str());
    count = 0;
    while (count < MAX_ITEMS && getline(file, arr[count])) {
        count++;
    }
    file.close();
}

  // If your Compiler Compiles Simple FILENAME passing inside ifstream, ofstream, iSimply wrile " fileName " instead of " fileName.c_str() "
  
void saveCategory(string fileName, string arr[], int count) {
    ofstream file(fileName.c_str());
    for (int i = 0; i < count; i++) {
        file << arr[i] << endl;
    }
    file.close();
}

void loadData() {
    loadCategory("tops.txt", tops, topCount);
    loadCategory("bottoms.txt", bottoms, bottomCount);
    loadCategory("footwear.txt", footwear, footwearCount);
    loadCategory("outerwear.txt", outerwear, outerwearCount);
}

void saveData() {
    saveCategory("tops.txt", tops, topCount);
    saveCategory("bottoms.txt", bottoms, bottomCount);
    saveCategory("footwear.txt", footwear, footwearCount);
    saveCategory("outerwear.txt", outerwear, outerwearCount);
}

//                         RANDOM INDEX 
// FIX 1: Guard against count == 0 to avoid rand() % 0 (undefined behavior)

int randomIndex(int count) {
    if (count <= 0) return 0;
    return rand() % count;
}

//                        ADD CLOTHES

void addClothes() {
    int choice;
    string item;

    cout << "\nAdd clothes to:";
    cout << "\n1. Tops\n2. Bottoms\n3. Footwear\n4. Outerwear\nChoice: ";
    cin >> choice;
    cin.ignore();

    if (choice < 1 || choice > 4) {
        cout << "Invalid choice.\n";
        return;
    }

    cout << "Enter items (type 'done' to finish):\n";

    while (true) {
        cout << "> ";
        getline(cin, item);

        if (item == "done")
            break;

        // FIX 2: Bounds check before adding to prevent overflow beyond MAX_ITEMS
        
        if (choice == 1) {
            if (topCount < MAX_ITEMS) tops[topCount++] = item;
            else cout << "Tops list is full (max " << MAX_ITEMS << ").\n";
        }
        else if (choice == 2) {
            if (bottomCount < MAX_ITEMS) bottoms[bottomCount++] = item;
            else cout << "Bottoms list is full (max " << MAX_ITEMS << ").\n";
        }
        else if (choice == 3) {
            if (footwearCount < MAX_ITEMS) footwear[footwearCount++] = item;
            else cout << "Footwear list is full (max " << MAX_ITEMS << ").\n";
        }
        else if (choice == 4) {
            if (outerwearCount < MAX_ITEMS) outerwear[outerwearCount++] = item;
            else cout << "Outerwear list is full (max " << MAX_ITEMS << ").\n";
        }
    }

    saveData();
    cout << "Clothes added successfully.\n";
}

//                       REMOVE CLOTHES 

void removeFromCategory(string arr[], int &count) {
    if (count == 0) {
        cout << "No items available.\n";
        return;
    }

    for (int i = 0; i < count; i++)
        cout << i + 1 << ". " << arr[i] << endl;

    int index;
    cout << "Select item number to remove: ";
    cin >> index;

    if (index < 1 || index > count) {
        cout << "Invalid selection.\n";
        return;
    }

    for (int i = index - 1; i < count - 1; i++)
        arr[i] = arr[i + 1];

    count--;
    cout << "Item removed successfully.\n";
}

void removeClothes() {
    int choice;
    cout << "\nRemove from:";
    cout << "\n1. Tops\n2. Bottoms\n3. Footwear\n4. Outerwear\nChoice: ";
    cin >> choice;

    if (choice == 1) removeFromCategory(tops, topCount);
    else if (choice == 2) removeFromCategory(bottoms, bottomCount);
    else if (choice == 3) removeFromCategory(footwear, footwearCount);
    else if (choice == 4) removeFromCategory(outerwear, outerwearCount);
    else cout << "Invalid choice.\n";

    saveData();
}

//                          SHOW WARDROBE
// FIX 3: Show "(empty)" when a category has no items

void showWardrobe() {
    cout << "\n--- TOPS ---\n";
    if (topCount == 0) cout << "(empty)\n";
    for (int i = 0; i < topCount; i++) cout << tops[i] << endl;

    cout << "\n--- BOTTOMS ---\n";
    if (bottomCount == 0) cout << "(empty)\n";
    for (int i = 0; i < bottomCount; i++) cout << bottoms[i] << endl;

    cout << "\n--- FOOTWEAR ---\n";
    if (footwearCount == 0) cout << "(empty)\n";
    for (int i = 0; i < footwearCount; i++) cout << footwear[i] << endl;

    cout << "\n--- OUTERWEAR ---\n";
    if (outerwearCount == 0) cout << "(empty)\n";
    for (int i = 0; i < outerwearCount; i++) cout << outerwear[i] << endl;
}

//                         WEATHER 

string getWeather() {
    string weather;
    cout << "\nEnter weather (summer / winter): ";
    cin >> weather;
    return weather;
}

//                       OUTFIT LOGIC 

void outfitInteraction(string weather) {
    if (topCount == 0 || bottomCount == 0 || footwearCount == 0) {
        cout << "Not enough clothes to generate an outfit.\n";
        return;
    }

    string currentTop = tops[randomIndex(topCount)];
    string currentBottom = bottoms[randomIndex(bottomCount)];
    string currentFootwear = footwear[randomIndex(footwearCount)];
    string currentOuterwear = "";

    if (weather == "winter" && outerwearCount > 0)
        currentOuterwear = outerwear[randomIndex(outerwearCount)];

    bool satisfied = false;

    while (!satisfied) {
        cout << "\n--- OUTFIT SUGGESTION ---\n";
        cout << "Top: " << currentTop << endl;
        cout << "Bottom: " << currentBottom << endl;
        cout << "Footwear: " << currentFootwear << endl;
        if (weather == "winter") {
            if (currentOuterwear.empty())
                cout << "Outerwear: (none available)\n";
            else
                cout << "Outerwear: " << currentOuterwear << endl;
        }

        string answer;
        cout << "\nAre you satisfied? (yes/no): ";
        cin >> answer;

        if (answer == "yes") {
            satisfied = true;
        } else {
            int option;
            cout << "\nWhat do you want to change?\n";
            cout << "1. Top\n2. Bottom\n3. Footwear\n";
            if (weather == "winter" && outerwearCount > 0) cout << "4. Outerwear\n";
            cout << "5. Generate new outfit\nChoice: ";
            cin >> option;

            if (option == 1) {
                // FIX 4: Use a separate variable for item selection to avoid overwriting 'option'
                int itemChoice;
                for (int i = 0; i < topCount; i++)
                    cout << i + 1 << ". " << tops[i] << endl;
                cin >> itemChoice;
                // FIX 5: Bounds check on item selection
                if (itemChoice >= 1 && itemChoice <= topCount)
                    currentTop = tops[itemChoice - 1];
                else
                    cout << "Invalid selection. Keeping current top.\n";
            }
            else if (option == 2) {
                int itemChoice;
                for (int i = 0; i < bottomCount; i++)
                    cout << i + 1 << ". " << bottoms[i] << endl;
                cin >> itemChoice;
                if (itemChoice >= 1 && itemChoice <= bottomCount)
                    currentBottom = bottoms[itemChoice - 1];
                else
                    cout << "Invalid selection. Keeping current bottom.\n";
            }
            else if (option == 3) {
                int itemChoice;
                for (int i = 0; i < footwearCount; i++)
                    cout << i + 1 << ". " << footwear[i] << endl;
                cin >> itemChoice;
                if (itemChoice >= 1 && itemChoice <= footwearCount)
                    currentFootwear = footwear[itemChoice - 1];
                else
                    cout << "Invalid selection. Keeping current footwear.\n";
            }
            else if (option == 4 && weather == "winter" && outerwearCount > 0) {
                int itemChoice;
                for (int i = 0; i < outerwearCount; i++)
                    cout << i + 1 << ". " << outerwear[i] << endl;
                cin >> itemChoice;
                if (itemChoice >= 1 && itemChoice <= outerwearCount)
                    currentOuterwear = outerwear[itemChoice - 1];
                else
                    cout << "Invalid selection. Keeping current outerwear.\n";
            }
            else if (option == 5) {
                currentTop = tops[randomIndex(topCount)];
                currentBottom = bottoms[randomIndex(bottomCount)];
                currentFootwear = footwear[randomIndex(footwearCount)];
                if (weather == "winter" && outerwearCount > 0)
                    currentOuterwear = outerwear[randomIndex(outerwearCount)];
            }
            else {
                cout << "Invalid option.\n";
            }
        }
    }

    cout << "\nFinal outfit confirmed. Have a great day!\n";
}

//                            Main Function
int main() {
    srand(time(0));
    loadData();

    int choice;
    do {
        cout << "\n=== WARDROBE MANAGER ===";
        cout << "\n1. Add Clothes";
        cout << "\n2. Remove Clothes";
        cout << "\n3. Show Wardrobe";
        cout << "\n4. Generate Outfit";
        cout << "\n5. Exit";
        cout << "\nChoice: ";
        cin >> choice;

        if (choice == 1) addClothes();
        else if (choice == 2) removeClothes();
        else if (choice == 3) showWardrobe();
        else if (choice == 4) outfitInteraction(getWeather());
        else if (choice != 5) cout << "Invalid choice. Please try again.\n";

    } while (choice != 5);

    cout << "Program exited successfully.\n";
    return 0;
}
