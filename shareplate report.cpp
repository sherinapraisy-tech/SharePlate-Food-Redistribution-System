#include <iostream>
#include <vector>
#include <list>
#include <set>
#include <map>
#include <string>
#include <fstream>
#include <algorithm>
#include <limits>
#include <stdexcept>
using namespace std;
#define LOW_STOCK_LIMIT 5
#define MAX_PROVIDERS 100
typedef unsigned int ID;
// ============ STRUCTURES ============
struct Location {
string place;
};
struct FoodInfo {
string category;
bool vegetarian;
Location pickupLocation;
};
struct Provider {
ID id;
string name;
string phone;
Location location;
};
struct Food {
ID id;
ID providerID;
string name;
int availableQty;
int originalQty;
FoodInfo info;
};
struct Recipient {
ID id;
string name;
int remainingDemand;
bool vegetarianOnly;
Location location;
};
struct Reservation {
ID id;
ID foodID;
ID recipientID;
int quantity;
string status;
};
// ============ FUNCTION POINTER ============
bool compareFoodPointers(Food* first, Food* second) {
return first->availableQty > second->availableQty;
}
// ============ ABSTRACT CLASS ============
class MatchingPolicy {
public:
virtual bool isEligible(
const Food& food,
const Recipient& recipient
) const = 0;
virtual string policyName() const = 0;
virtual ~MatchingPolicy() {}
};
// ============ INHERITANCE ============
class GeneralPolicy : public MatchingPolicy {
public:
bool isEligible(
const Food& food,
const Recipient& recipient
) const override {
return food.availableQty > 0 &&
recipient.remainingDemand > 0;
}
string policyName() const override {
return "General Matching";
}
};
class VegetarianPolicy : public MatchingPolicy {
public:
bool isEligible(
const Food& food,
const Recipient& recipient
) const override {
return food.availableQty > 0 &&
recipient.remainingDemand > 0 &&
food.info.vegetarian;
}
string policyName() const override {
return "Vegetarian Matching";
}
};
// ============ SHAREPLATE CLASS ============
class SharePlate {
private:
Provider providers[MAX_PROVIDERS];
int providerCount;
vector<Food> foods;
vector<Recipient> recipients;
vector<Reservation> reservations;
list<string> history;
set<ID> providerIDs;
set<ID> foodIDs;
set<ID> recipientIDs;
map<ID, size_t> foodIndex;
ID nextProviderID;
ID nextFoodID;
ID nextRecipientID;
ID nextReservationID;
static int activeObjects;
static int totalReservations;
// 1D array
int impactTotals[4];
// 2D array
bool compatibility[2][2] = {
{true, true},
{false, true}
};
// Call by value
int checkedQuantity(int quantity) const {
return quantity;
}
// Call by reference
void addQuantity(int& quantity, int amount) {
quantity += amount;
}
// Recursive function
int totalDonatedRecursive(size_t position) const {
if (position >= foods.size())
return 0;
return foods[position].originalQty +
totalDonatedRecursive(position + 1);
}
void clearInput() {
cin.ignore(numeric_limits<streamsize>::max(), '\n');
}
int readNumber(const string& message) {
int value;
cout << message;
while (!(cin >> value) || value <= 0) {
if (cin.eof())
throw runtime_error("Input ended.");
cout << "Enter a positive number: ";
cin.clear();
clearInput();
}
clearInput();
return value;
}
int readYesNo(const string& message) {
int value;
cout << message;
while (!(cin >> value) ||
(value != 0 && value != 1)) {
if (cin.eof())
throw runtime_error("Input ended.");
cout << "Enter 1 for Yes or 0 for No: ";
cin.clear();
clearInput();
}
clearInput();
return value;
}
string readText(const string& message) {
string value;
cout << message;
getline(cin, value);
if (value.empty())
throw invalid_argument("Name or text cannot be empty.");
return value;
}
// Pointer returned from a function
Provider* findProvider(ID id) {
for (int i = 0; i < providerCount; ++i) {
if (providers[i].id == id)
return &providers[i];
}
return NULL;
}
// Map iterator and pointer return
Food* findFood(ID id) {
map<ID, size_t>::iterator it = foodIndex.find(id);
if (it == foodIndex.end())
return NULL;
if (it->second >= foods.size())
return NULL;
return &foods[it->second];
}
Recipient* findRecipient(ID id) {
for (size_t i = 0; i < recipients.size(); ++i) {
if (recipients[i].id == id)
return &recipients[i];
}
return NULL;
}
Reservation* findReservation(ID id) {
for (size_t i = 0; i < reservations.size(); ++i) {
if (reservations[i].id == id)
return &reservations[i];
}
return NULL;
}
// Pointer passed as a function argument
void printFoodDetails(Food* food) const {
if (food == NULL) {
cout << "Food not found.\n";
return;
}
cout << "\nFood ID: " << food->id
<< "\nName: " << food->name
<< "\nCategory: " << food->info.category
<< "\nAvailable quantity: " << food->availableQty
<< "\nVegetarian: "
<< (food->info.vegetarian ? "Yes" : "No")
<< "\nPickup location: "
<< food->info.pickupLocation.place << "\n";
}
// Inline function
inline bool isLowStock(int quantity) const {
return quantity > 0 &&
quantity <= LOW_STOCK_LIMIT;
}
public:
// Constructor and this pointer
SharePlate() {
this->providerCount = 0;
this->nextProviderID = 1;
this->nextFoodID = 1;
this->nextRecipientID = 1;
this->nextReservationID = 1;
for (int i = 0; i < 4; ++i)
this->impactTotals[i] = 0;
activeObjects++;
}
// Destructor
~SharePlate() {
activeObjects--;
}
// Static member functions
static int getActiveObjects() {
return activeObjects;
}
static int getTotalReservations() {
return totalReservations;
}
// ============ FUNCTION OVERLOADING ============
void displayFood() const {
bool found = false;
cout << "\nAVAILABLE FOOD\n";
for (const Food& food : foods) {
if (food.availableQty > 0) {
found = true;
cout << "ID: " << food.id
<< " | " << food.name
<< " | Qty: " << food.availableQty
<< "\n";
}
}
if (!found)
cout << "No food available.\n";
}
// Overloaded function - no separate menu option
void displayFood(ID id) const {
for (const Food& food : foods) {
if (food.id == id) {
cout << "Food: " << food.name
<< " | Qty: " << food.availableQty
<< "\n";
return;
}
}
cout << "Food ID not found.\n";
}
// ============ PROVIDER REGISTRATION ============
void registerProvider() {
if (providerCount >= MAX_PROVIDERS)
throw runtime_error("Provider storage is full.");
Provider p;
p.id = nextProviderID++;
p.name = readText("Enter provider name: ");
p.phone = readText("Enter phone number: ");
p.location.place = readText("Enter location: ");
providers[providerCount++] = p;
providerIDs.insert(p.id);
cout << "Provider registered. ID: "
<< p.id << "\n";
}
void displayProviders() const {
if (providerCount == 0) {
cout << "No providers registered.\n";
return;
}
for (int i = 0; i < providerCount; ++i) {
cout << "ID: " << providers[i].id
<< " | " << providers[i].name
<< " | " << providers[i].phone
<< " | " << providers[i].location.place
<< "\n";
}
}
// ============ FOOD REGISTRATION ============
void registerFood() {
Food f;
f.id = nextFoodID++;
f.name = readText("Enter food name: ");
f.info.category = readText("Enter food category: ");
f.availableQty =
checkedQuantity(readNumber("Enter surplus quantity: "));
f.originalQty = f.availableQty;
f.info.vegetarian =
(readYesNo("Vegetarian? (1=Yes, 0=No): ") == 1);
f.info.pickupLocation.place =
readText("Enter pickup location: ");
displayProviders();
f.providerID =
static_cast<ID>(readNumber("Enter provider ID: "));
if (findProvider(f.providerID) == NULL) {
--nextFoodID;
throw invalid_argument("Provider ID does not exist.");
}
foods.push_back(f);
foodIDs.insert(f.id);
foodIndex[f.id] = foods.size() - 1;
history.push_back("Food registered: " + f.name);
cout << "Food registered. ID: " << f.id << "\n";
}
// ============ FOOD SEARCH ============
void searchFood() {
string keyword = readText("Enter food name or category: ");
bool found = false;
for (const Food& food : foods) {
string name = food.name;
string category = food.info.category;
transform(
name.begin(), name.end(),
name.begin(), ::tolower
);
transform(
category.begin(), category.end(),
category.begin(), ::tolower
);
string key = keyword;
transform(
key.begin(), key.end(),
key.begin(), ::tolower
);
if (name.find(key) != string::npos ||
category.find(key) != string::npos) {
cout << "ID: " << food.id
<< " | " << food.name
<< " | Available: " << food.availableQty
<< "\n";
found = true;
}
}
if (!found)
cout << "No matching food found.\n";
}
// ============ RECIPIENT REGISTRATION ============
void registerRecipient() {
Recipient r;
r.id = nextRecipientID++;
r.name = readText("Enter recipient name: ");
r.remainingDemand =
readNumber("Enter required quantity: ");
r.vegetarianOnly =
(readYesNo("Vegetarian food only? (1=Yes, 0=No): ") == 1);
r.location.place = readText("Enter location: ");
recipients.push_back(r);
recipientIDs.insert(r.id);
cout << "Recipient registered. ID: "
<< r.id << "\n";
}
void displayRecipients() const {
if (recipients.empty()) {
cout << "No recipients registered.\n";
return;
}
for (const Recipient& r : recipients) {
cout << "ID: " << r.id
<< " | " << r.name
<< " | Demand: " << r.remainingDemand
<< " | Vegetarian only: "
<< (r.vegetarianOnly ? "Yes" : "No")
<< "\n";
}
}
// ============ SMART MATCHING ============
void smartMatching() {
ID recipientID =
static_cast<ID>(readNumber("Enter recipient ID: "));
Recipient* recipient = findRecipient(recipientID);
if (recipient == NULL)
throw invalid_argument("Recipient not found.");
// Dynamic allocation of abstract-class pointer
MatchingPolicy* policy = NULL;
if (recipient->vegetarianOnly)
policy = new VegetarianPolicy();
else
policy = new GeneralPolicy();
try {
vector<Food*> matches;
for (Food& food : foods) {
int row = recipient->vegetarianOnly ? 1 : 0;
int column = food.info.vegetarian ? 1 : 0;
// Nested if statements
if (compatibility[row][column]) {
if (policy->isEligible(food, *recipient)) {
matches.push_back(&food);
}
}
}
// Function pointer used for sorting
bool (*sortRule)(Food*, Food*) =
compareFoodPointers;
sort(matches.begin(), matches.end(), sortRule);
cout << "\nMatching policy: "
<< policy->policyName() << "\n";
if (matches.empty())
cout << "No suitable food found.\n";
for (Food* food : matches) {
int suggested =
min(food->availableQty, recipient->remainingDemand);
cout << food->name
<< " | Available: " << food->availableQty
<< " | Suggested: " << suggested
<< "\n";
}
}
catch (...) {
delete policy;
throw;
}
// Delete dynamically allocated memory
delete policy;
policy = NULL;
}
// ============ FOOD RESERVATION ============
void reserveFood() {
ID foodIDValue =
static_cast<ID>(readNumber("Enter food ID: "));
ID recipientID =
static_cast<ID>(readNumber("Enter recipient ID: "));
int quantity =
readNumber("Enter quantity to reserve: ");
Food* food = findFood(foodIDValue);
Recipient* recipient = findRecipient(recipientID);
if (food == NULL || recipient == NULL)
throw invalid_argument("Invalid food or recipient ID.");
if (food->availableQty < quantity)
throw invalid_argument("Not enough food available.");
if (recipient->remainingDemand < quantity)
throw invalid_argument("Quantity exceeds recipient demand.");
if (recipient->vegetarianOnly &&
!food->info.vegetarian)
throw invalid_argument("Recipient requires vegetarian food.");
food->availableQty -= quantity;
recipient->remainingDemand -= quantity;
Reservation r;
r.id = nextReservationID++;
r.foodID = foodIDValue;
r.recipientID = recipientID;
r.quantity = quantity;
r.status = "Reserved";
reservations.push_back(r);
totalReservations++;
history.push_back("Reservation created.");
cout << "Reservation successful. Reservation ID: "
<< r.id << "\n";
}
// ============ DISPLAY RESERVATIONS ============
void displayReservations() const {
if (reservations.empty()) {
cout << "No reservations found.\n";
return;
}
vector<Reservation> recent = reservations;
reverse(recent.begin(), recent.end());
for (const Reservation& r : recent) {
cout << "Reservation: " << r.id
<< " | Food: " << r.foodID
<< " | Recipient: " << r.recipientID
<< " | Qty: " << r.quantity
<< " | Status: " << r.status
<< "\n";
}
}
// ============ CANCEL RESERVATION ============
void cancelReservation() {
ID id =
static_cast<ID>(readNumber("Enter reservation ID: "));
Reservation* r = findReservation(id);
if (r == NULL)
throw invalid_argument("Reservation not found.");
if (r->status != "Reserved")
throw invalid_argument("Only reserved items can be cancelled.");
Food* food = findFood(r->foodID);
Recipient* recipient = findRecipient(r->recipientID);
if (food != NULL)
addQuantity(food->availableQty, r->quantity);
if (recipient != NULL)
addQuantity(recipient->remainingDemand, r->quantity);
r->status = "Cancelled";
history.push_back("Reservation cancelled.");
cout << "Reservation cancelled and quantities restored.\n";
}
// ============ CONFIRM PICKUP ============
void confirmPickup() {
ID id =
static_cast<ID>(readNumber("Enter reservation ID: "));
Reservation* r = findReservation(id);
if (r == NULL)
throw invalid_argument("Reservation not found.");
if (r->status != "Reserved")
throw invalid_argument("Pickup is not available for this reservation.");
r->status = "Collected";
history.push_back("Food collected.");
cout << "Pickup confirmed.\n";
}
// ============ LOW STOCK ALERT ============
void lowStockAlert() const {
if (foods.empty()) {
cout << "No food records.\n";
return;
}
vector<int> quantities;
for (const Food& food : foods)
quantities.push_back(food.availableQty);
vector<int>::iterator lowest =
min_element(quantities.begin(), quantities.end());
vector<int>::iterator highest =
max_element(quantities.begin(), quantities.end());
cout << "Lowest stock: " << *lowest
<< " | Highest stock: " << *highest
<< "\n";
int zeroCount =
static_cast<int>(
count(quantities.begin(), quantities.end(), 0)
);
cout << "Out-of-stock food items: "
<< zeroCount << "\n";
for (const Food& food : foods) {
if (food.availableQty == 0)
cout << food.name << " - OUT OF STOCK\n";
else if (isLowStock(food.availableQty))
cout << food.name << " - LOW STOCK\n";
}
}
// ============ IMPACT REPORT ============
void impactReport() {
impactTotals[0] = totalDonatedRecursive(0);
impactTotals[1] = 0;
impactTotals[2] = 0;
impactTotals[3] = 0;
for (const Reservation& r : reservations) {
if (r.status == "Collected")
impactTotals[1] += r.quantity;
else if (r.status == "Reserved")
impactTotals[2] += r.quantity;
}
for (const Food& food : foods)
impactTotals[3] += food.availableQty;
cout <<
"\n========== SHAREPLATE IMPACT REPORT ==========\n";
cout << "Total food donated: "
<< impactTotals[0] << "\n";
cout << "Food collected: "
<< impactTotals[1] << "\n";
cout << "Food reserved: "
<< impactTotals[2] << "\n";
cout << "Food remaining: "
<< impactTotals[3] << "\n";
cout << "Total reservations: "
<< getTotalReservations() << "\n";
cout << "Active SharePlate objects: "
<< getActiveObjects() << "\n";
// STL find algorithm and set iterator
if (!providerIDs.empty()) {
ID firstID = *providerIDs.begin();
set<ID>::iterator found =
find(providerIDs.begin(), providerIDs.end(), firstID);
if (found != providerIDs.end())
cout << "Provider ID verified: " << *found << "\n";
}
cout << "==============================================\n";
}
// ============ FILE HANDLING ============
void saveData() const {
ofstream file("shareplate_records.txt");
if (!file.is_open())
throw runtime_error("Could not open output file.");
file << "SHAREPLATE RECORDS\n\nPROVIDERS\n";
for (int i = 0; i < providerCount; ++i) {
file << providers[i].id << "|"
<< providers[i].name << "|"
<< providers[i].phone << "|"
<< providers[i].location.place << "\n";
}
file << "\nFOOD RECORDS\n";
for (const Food& f : foods) {
file << f.id << "|"
<< f.providerID << "|"
<< f.name << "|"
<< f.info.category << "|"
<< f.originalQty << "|"
<< f.availableQty << "|"
<< f.info.vegetarian << "|"
<< f.info.pickupLocation.place << "\n";
}
file << "\nRECIPIENTS\n";
for (const Recipient& r : recipients) {
file << r.id << "|"
<< r.name << "|"
<< r.remainingDemand << "|"
<< r.vegetarianOnly << "|"
<< r.location.place << "\n";
}
file << "\nRESERVATIONS\n";
for (const Reservation& r : reservations) {
file << r.id << "|"
<< r.foodID << "|"
<< r.recipientID << "|"
<< r.quantity << "|"
<< r.status << "\n";
}
if (!file.good())
throw runtime_error("An error occurred while writing records.");
file.close();
cout << "Records saved to shareplate_records.txt.\n";
}
// ============ MENU ============
void menu() {
int choice;
do {
cout << "\n========== SHAREPLATE ==========\n";
cout << "1. Register Provider\n";
cout << "2. Display Providers\n";
cout << "3. Register Food\n";
cout << "4. Display Available Food\n";
cout << "5. Search Food\n";
cout << "6. Register Recipient\n";
cout << "7. Display Recipients\n";
cout << "8. Smart Matching\n";
cout << "9. Reserve Food\n";
cout << "10. Display Reservations\n";
cout << "11. Cancel Reservation\n";
cout << "12. Confirm Pickup\n";
cout << "13. Low Stock Alert\n";
cout << "14. Impact Report\n";
cout << "15. Save Records\n";
cout << "0. Exit\n";
cout << "Enter choice: ";
if (!(cin >> choice)) {
if (cin.eof())
break;
cout << "Invalid menu input.\n";
cin.clear();
clearInput();
continue;
}
clearInput();
try {
switch (choice) {
case 1:
registerProvider();
break;
case 2:
displayProviders();
break;
case 3:
registerFood();
break;
case 4:
displayFood();
break;
case 5:
searchFood();
break;
case 6:
registerRecipient();
break;
case 7:
displayRecipients();
break;
case 8:
smartMatching();
break;
case 9:
reserveFood();
break;
case 10:
displayReservations();
break;
case 11:
cancelReservation();
break;
case 12:
confirmPickup();
break;
case 13:
lowStockAlert();
break;
case 14:
impactReport();
break;
case 15:
saveData();
break;
case 0:
cout << "Thank you for using SharePlate.\n";
break;
default:
cout << "Invalid menu choice.\n";
}
}
catch (const exception& error) {
cout << "Error: " << error.what() << "\n";
}
} while (choice != 0);
}
};
// ============ STATIC VARIABLES ============
int SharePlate::activeObjects = 0;
int SharePlate::totalReservations = 0;
// ============ MAIN FUNCTION ============
int main() {
try {
SharePlate app;
app.menu();
}
catch (const exception& error) {
cout << "Program error: " << error.what() << "\n";
}
return 0;
}
