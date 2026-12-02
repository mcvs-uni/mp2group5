#include <iostream>
#include <fstream>
#include <string>
#include <cstdio>
#include <iomanip>
#include <cctype>
#include <ctime>
#include <sstream>
#include <regex>
using namespace std;

const int MAX_ROWS=26;
const int MAX_SEATS=26;
const int MAX_SEAT_LIST=MAX_ROWS*MAX_SEATS;
const int MAX_CUSTOMERS = 999;
const int CUSTOMER_INFO_FIELDS = 5;

const string paymentTypes[3]={"Credit Card", "GCash", "PayPal"};
const string cinemaTypes[7]={"Regular", "IMAX", "IMAX with 3D", "Digital Theater", "ScreenX", "Director's Club", "4DX"};
const string movieGenres[8] = {"Action", "Romance", "Comedy", "Drama", "Horror", "Sci-Fi", "Animated", "Documentary"};
const string movieRatings[5] = {"G", "PG", "R-13", "R-16", "R-18"};

const std::string CUSTOMER_LIST_FILE = "Customer List.txt";
const std::string USED_IDS_FILE = "Used Customer IDs.txt";
const std::string TEMP_LIST_FILE = "Temporary Customer List.txt";

bool VerifyManagement();   //locks 2 and 3

/*void addCustomer();
void ShowCustomerMenu();
void ShowAllCustomers();
void ShowCustomer();
void DeleteCustomer();
std::string GenerateCustomerID();
int LoadCustomers(std::string CustomerIDs[], std::string CustomerInfo[][CUSTOMER_INFO_FIELDS]);

//Validation functions (validation.cpp)
bool ValidateEmail(const std::string& Email);
bool ValidateBirthday(const std::string& Birthday);
int CalculateAge(const std::string& Birthday);

//Input helpers (validation.cpp)
std::string Trim(const std::string& text);
std::string ReadLine();
std::string ReadRequired(const std::string& errorMessage);
int ReadInt(int minValue, int maxValue, const std::string& errorMessage);

//File handling functions (filehandler.cpp)
bool CreateCustomerFile(const std::string& CustomerID, const std::string& CustomerName, const std::string& Address, const std::string& MobileNum, const std::string& Birthday, const std::string& Email);
bool UpdateCustomerList(const std::string& CustomerID, const std::string& CustomerName);
bool DeleteCustomerFile(const std::string& CustomerID);
bool RemoveCustomerFromList(const std::string& CustomerID);
bool CustomerExists(const std::string& CustomerID);
bool CustomerIDWasUsed(const std::string& CustomerID);*/

class ValidationHelpers{
  public:
  ValidationHelpers(){}

  bool digitCheck(char ch) {
    return ch >= '0' && ch <= '9';
  }

  bool digitCheckString(const string& text) {
    if (text.empty()) return false;
    for (size_t i = 0; i < text.length(); i++) {
      if (!digitCheck(text[i])) return false;
    }
    return true;
  }

  string trim(const string& text){
    size_t start = text.find_first_not_of(" \t\r\n");
    if (start == string::npos) return "";
    size_t end = text.find_last_not_of(" \t\r\n");
    return text.substr(start, end - start + 1);
  }

  string readLine(){
    string line;
    if (!getline(cin, line)){
      cout << "\nInput closed. Exiting.\n";
      return "";
    }
    return trim(line);
  }

  string readRequired(const string& errorMessage) {
    string value = readLine();
    while (value.empty()) {
      cout<<errorMessage<<endl;
      cout<<"Please try again: ";
      value = readLine();
      }
    return value;
  }

  bool integerValidation(int &number){
    if(!(cin>>number)){ 
    cin.clear();
    cin.ignore(1000, '\n');
    return false;
    }
    cin.ignore(1000, '\n'); 
    return true; 
  }

  bool floatValidation(float &number){
    if(!(cin>>number)){
    cin.clear();
    cin.ignore(1000, '\n');
    return false; 
    }
    cin.ignore(1000, '\n'); 
    return true; 
  }

  bool mobileNumberValidation(const string& mobile) {
    if (mobile.length() != 13) return false;
    if (mobile[0] != '+' || mobile[1] != '6' || mobile[2] != '3' || mobile[3] != '9') return false;

    for (int i = 3; i < (int)mobile.length(); i++) {
      if(mobile[i]<'0' || mobile[i]>'9') return false;
    }
    return true;
  }

  bool contactNumberValidation(const string& contactNumber) {
    static const regex contactNumberPattern(R"(^\+63(9[0-9]{9}|[2-8][0-9]{8})$)");
    return regex_match(contactNumber, contactNumberPattern);
  }

  int modeofPaymentValidation(string payment){
    int i;
    for(i=0; i<3; i++){
      if(makeUppercase(payment)==makeUppercase(paymentTypes[i])) return i; 
    }
    return -1; 
  }

  int cinemaTypeValidation (string cinemaType) {
    int i;
    for(i=0; i<7; i++){
      if(makeUppercase(cinemaType)==makeUppercase(cinemaTypes[i])) return i; 
    }
    return -1; 
  }

  int genreValidation(const string genre){
    int i;
    for(i=0; i<8; i++){
      if(makeUppercase(genre)==makeUppercase(movieGenres[i])) return i; 
    }
    return -1;
  }

  int ratingValidation(const string rating){
    int i;
    for(i=0; i<5; i++){
      if(makeUppercase(rating)==makeUppercase(movieRatings[i])) return i; 
    }
    return -1;
  }

  bool emailValidation(const string& email) {
        int atposition = -1;
        for (int i = 0; i < (int)email.length(); i++) {
            if (email[i] == ' ') return false;
            if (email[i] == '@') {
                if (atposition != -1) return false;
                atposition = i;
            }
        }

        if (atposition <= 0 || atposition == (int)email.length() - 1) return false;
        for (int i = atposition + 1; i < (int)email.length(); i++) {
            if (email[i] == '.') {
                if (i > atposition + 1 && i < (int)email.length() - 1) return true;
            }
        }
        return false;
  }

  bool idValidation(string ID, char prefix){
    if(ID.length()!=5 || ID[0]!=prefix || ID[1]!='-') return false;
    for(int i=2; i<5; i++){
      if(ID[i]<'0' || ID[i]>'9') return false;
    }
    return true;
  }

  string makeUppercase(string text){
    int i;
    for(i=0; i<(int)text.length(); i++){
      text[i]=toupper(text[i]); 
    }
    return text; 
  }

  int splitSeats(string text, string seatList[], int maxCount){
    int i, count=0;
    string current="";

    for(i=0; i<=(int)text.length(); i++){
      if(i==(int)text.length() || text[i]==' ' || text[i]==',' || text[i]=='\t'){
        if(current!=""){
          if(count<maxCount) seatList[count]=current; 
          count++; 
          current="";
        }
      }
      else current+=text[i];
    }
    return count;
  }

  bool seatValidation(string seat, int rows, int seatsPerRow){
    int count, i, k, seatNumber;
    string seatList[MAX_SEAT_LIST];

    count=splitSeats(makeUppercase(seat), seatList, MAX_SEAT_LIST); 
    if(count==0){ 
      cout<<"Invalid input. Please enter at least one seat."<<endl;
      return false;
    }
    if(count>MAX_SEAT_LIST){ 
      cout<<"Invalid input. That is more seats than the cinema has."<<endl;
      return false;
    }

    for(i=0; i<count; i++){
      if(seatList[i][0]<'A' || seatList[i][0]>'Z' || seatList[i].length()<2 || seatList[i][1]=='0'){
        cout<<"Invalid seat "<<seatList[i]<<". Please follow the format (A1)."<<endl;
        return false;
      }
      seatNumber=0;
      for(k=1; k<(int)seatList[i].length(); k++){
        if(seatList[i][k]<'0' || seatList[i][k]>'9'){
          cout<<"Invalid seat "<<seatList[i]<<". Please follow the format (A1)."<<endl;
          return false;
        }
        if(seatNumber<=MAX_SEATS) seatNumber=(seatNumber*10)+(seatList[i][k]-'0');
      }

      if(seatList[i][0]-'A'>=rows || seatNumber>seatsPerRow){
        cout<<"Seat "<<seatList[i]<<" does not exist. Rows are A to "<<(char)('A'+rows-1);
        cout<<" and seat numbers are 1 to "<<seatsPerRow<<"."<<endl;
        return false;
      }

      for(k=0; k<i; k++){
        if(seatList[k]==seatList[i]){
          cout<<"Seat "<<seatList[i]<<" was entered more than once."<<endl;
          return false;
        }
      }
    } 
  return true;
  }

  string formatSeats(string seat){
    int count, i;
    string seatList[MAX_SEAT_LIST], result="";

    count=splitSeats(makeUppercase(seat), seatList, MAX_SEAT_LIST);
    for(i=0; i<count && i<MAX_SEAT_LIST; i++){
      if(result!="") result+=" ";
      result+=seatList[i];
    }
    return result;
  }

  static bool isLeapYear(int y){
    return (y % 4 == 0 && y % 100 != 0) || (y % 400 == 0);
  }

  static int daysInMonth(int month, int year){
    static const int days[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (month == 2 && isLeapYear(year)) return 29;
    return days[month - 1];
  }
 
  static void getCurrentDate(int& year, int& month, int& day){
      time_t now = time(nullptr);
      tm local{};
  #ifdef _WIN32
      localtime_s(&local, &now);   // Windows version
  #else
      localtime_r(&now, &local);   // Linux/macOS version
  #endif
      year = local.tm_year + 1900;
      month = local.tm_mon + 1;
      day = local.tm_mday;
  }

  static void parseBirthday(const string& b, int& month, int& day, int& year){
      month = stoi(b.substr(0, 2));
      day = stoi(b.substr(3, 2));
      year = stoi(b.substr(6, 4));
  }

  bool confirmationValidation(string question){
    string answer;
    cout<<question<<" Y/N: ";
    getline(cin, answer);
    while(answer!="Y" && answer!="y" && answer!="N" && answer!="n"){
      cout<<"Invalid input. Please enter only Y or N: ";
      getline(cin, answer);
    }
    return (answer=="Y" || answer=="y");
  }
};

class Records{
  public:
  Records(){
    id="";
  }

  string setID(string newID){
    id=newID;
    return id;
  }

  string getFileName(){
    return id+".txt";
  }

  bool ifFileExists(){
    ifstream file(getFileName());
    if(file.is_open()){
      file.close();
      return true;
    }
    else return false;
  }

  bool deleteFile(){
    return remove(getFileName().c_str())==0;
  }

  string generateNewID(char prefix){
    string newID, line;
    int counter, highestNumber=0;

    ifstream file1("Used IDs.txt");
    if(file1.is_open()){
      while(getline(file1, line)){
        if(line.length()==5 && line[0]==prefix && line[1]=='-'){
          counter=stoi(line.substr(2, 3));
          if(counter>highestNumber) highestNumber=counter;
        }
      }
    }
    file1.close();

   counter=highestNumber+1;

    if(counter>999){ 
      return "No more IDs available.";
    }

    newID="";
    newID+=prefix;
    if(counter<10) newID+="-00";
    else if(counter<100) newID+="-0";
    else newID+="-";
    newID+=to_string(counter);

    return newID;
  }

  void saveUsedIDs(string ID){
    ofstream file2("Used IDs.txt", ios::app);
    if(file2.is_open()){
      file2<<ID<<endl;
      file2.close();
    }
    else cout<<"Error in saving ID.\n";
  }

  bool addToRecords(const string& ID, const string& text, const string& type){
    ofstream list(type+" List.txt", ios::app);
    if (!list) return false;
    list << ID << " " << text << "\n";
    list.close();
 
    saveUsedIDs(ID);
    return true;
  } 

  bool removeFileFromList(const string& ID, const string& type){
    ifstream list(type+" List.txt");
    if (!list) return false;
    ofstream temp("Temporary.txt");
    if (!temp) return false;
 
    const string prefix = ID + " ";
    string line;
    while (getline(list, line)) {
        if (line.empty()) continue;
        if (line.compare(0, prefix.size(), prefix) != 0) {
            temp << line << "\n";
        }
    }
    list.close();
    temp.close();
 
    remove((type+" List.txt").c_str());
    return rename("Temporary.txt", (type+" List.txt").c_str()) == 0;
  }

  bool displayFile(const string& ID){
    string line;
    ifstream file(ID+".txt");
    if(!file.is_open()){
      cout<<ID<<" does not exist.\n";
      return false;
    }
    while(getline(file, line)){
      cout<<line<<"\n";
    }
    file.close();
    return true;
  }

  void displayList(const string& type){
    string line;
    ifstream list(type+" List.txt");
    if (!list) {
      cout<<"No "<<type<<"s have been added yet.\n";
      return;
    }
 
    bool any = false;
    while (getline(list, line)){
      if (line.empty()) continue;
      if (!any){
          cout<<"\nALL "<<input.makeUppercase(type)<<"S\n";
          any=true;
      }
      cout<<line<<"\n";
    }
 
    if(!any) cout<<"No "<<type<<"s have been added yet.\n";
  }

  bool isCustomerRegistered(const string& type, const string& name, const string& birthday){
    string line, listedName, customerID, fileLine;
    int space, lineNumber=0;

    ifstream list(type+" List.txt");
    if(!list.is_open()) return false;

    while(getline(list, line)){
      space=line.find(' ');
      if(space<0) continue;
      customerID=line.substr(0, space);
      listedName=line.substr(space+1);
      
      if(input.makeUppercase(listedName)==input.makeUppercase(name)){
        ifstream customerFile(customerID+".txt");

        while(getline(customerFile, fileLine)){
          lineNumber++;
          if(lineNumber==4 && fileLine==birthday){
            customerFile.close();
            list.close();
            return true;
          }
        }
        customerFile.close();
      }
    }
    list.close();
    return false;
  }

bool isCinemaRegistered (const string& type, const string& name, const string& address) {
  string line, listedName, cinemaID, fileLine;
  int space, lineNumber = 0;

  ifstream list(type+" List.txt");
  if(!list.is_open()) return false;

  while(getline(list,line)) {
    space=line.find(' ');
    if (space<0) continue;
    cinemaID=line.substr(0, space);
    listedName=line.substr(space + 1);

    if (input.makeUppercase(listedName)==input.makeUppercase(name)) {
      ifstream cinemaFile(cinemaID+".txt");
      lineNumber=0;
    
      while(getline(cinemaFile,fileLine)) {
        lineNumber++;
        if(lineNumber==2&&input.makeUppercase(fileLine)==input.makeUppercase(address)){
          cinemaFile.close();
          list.close();
          return true;
        }
      }
      cinemaFile.close();
    }
  }
  list.close();
  return false;
}

  bool isIDinList(const string& ID, const string& type){
    string line;
    ifstream list(type+" List.txt");
    if(!list.is_open()) return false;
    while(getline(list, line)){
      if(line.compare(0, ID.length()+1, ID+" ")==0){
        list.close();
        return true;
      }
    }
    list.close();
    return false;
  }

  bool isListEmpty(const string& type){
    string line;
    ifstream list(type+" List.txt");
    if(!list.is_open()) return true;

    while(getline(list, line)){
      if(!line.empty()){
        list.close();
        return false;
      }
    }
    list.close();
    return true;
  }

  protected:
  string id;
  ValidationHelpers input;
};

class CustomerRecords: public Records{
  public:
  CustomerRecords():Records(){}
  bool birthdayValidation(const string& birthday){
    int month, day, year, currentYear, currentMonth, currentDay;

    if(birthday.length()!=10 || birthday[2]!='/' || birthday[5]!='/') return false;
    if(!input.digitCheckString(birthday.substr(0, 2)) || !input.digitCheckString(birthday.substr(3, 2)) ||
       !input.digitCheckString(birthday.substr(6, 4))) return false;

    input.parseBirthday(birthday, month, day, year);
    if(year<1900 || month<1 || month>12) return false;
    if(day<1 || day>input.daysInMonth(month, year)) return false;

    input.getCurrentDate(currentYear, currentMonth, currentDay);
    if(year>currentYear) return false;
    if(year==currentYear && month>currentMonth) return false;
    if(year==currentYear && month==currentMonth && day>currentDay) return false;
    return true;
  }

  int calculateAge(const string& birthday){
    int birthMonth, birthDay, birthYear, currentYear, currentMonth, currentDay, age;
    input.getCurrentDate(currentYear, currentMonth, currentDay);
    input.parseBirthday(birthday, birthMonth, birthDay, birthYear);
    age=currentYear-birthYear;
    if(birthMonth>currentMonth || (birthMonth==currentMonth && birthDay>currentDay)) age--;
    return age;
  }

  void addCustomer(){
    string lastName, givenName, middleInitial, houseNumber, streetName, subdivisionName, barangayName, cityName;

    cout<<"\nADD CUSTOMER\n";

    cout<<"Enter Last Name: ";
    lastName=input.readRequired("Last Name is required.");
    cout<<"Enter Given Name: ";
    givenName=input.readRequired("Given Name is required.");
    cout<<"Enter Middle Initial (optional, leave blank if none, no period): ";
    middleInitial=input.readLine();

    if(middleInitial.empty()) customerName=lastName+", "+givenName;
    else customerName=lastName+", "+givenName+" "+middleInitial+".";

    cout<<"Enter House Number: ";
    houseNumber=input.readRequired("House Number is required.");
    cout<<"Enter Street Name (optional): ";
    streetName=input.readLine();
    cout<<"Enter Subdivision/Building Name (optional): ";
    subdivisionName=input.readLine();
    cout<<"Enter Barangay: ";
    barangayName=input.readRequired("Barangay is required.");
    cout<<"Enter City/Municipality: ";
    cityName=input.readRequired("City/Municipality is required.");

    address=houseNumber;
    if(!streetName.empty()) address+=", "+streetName;
    if(!subdivisionName.empty()) address+=", "+subdivisionName;
    address+=", "+barangayName+", "+cityName;

    cout<<"Enter Mobile Number (+639XXXXXXXXX): ";
    mobileNumber=input.readLine();
    while(!input.mobileNumberValidation(mobileNumber)){
      if(mobileNumber.empty()) cout<<"Mobile number is required: ";
      else cout<<"Invalid Mobile Number. Please use the format +639XXXXXXXXX: ";
      mobileNumber=input.readLine();
    }

    cout<<"Enter Birthday (MM/DD/YYYY): ";
    birthday=input.readLine();
    while(!birthdayValidation(birthday) || calculateAge(birthday)<18){
      if(birthday.empty()) cout<<"Birthday is required: ";
      else if(!birthdayValidation(birthday)) cout<<"Invalid Birthday. Please use the format MM/DD/YYYY: ";
      else cout<<"Customer must be 18 years old or older. Please enter another birthday: ";
      birthday=input.readLine();
    }

    if(isCustomerRegistered("Customer", customerName, birthday)){
      cout<<customerName<<" is already registered. Customer was not added.\n";
      return;
    }

    cout<<"Enter Email Address: ";
    email=input.readLine();
    while(!input.emailValidation(email)){
      if(email.empty()) cout<<"Email address is required: ";
      else cout<<"Invalid Email Address. Please enter a valid email address: ";
      email=input.readLine();
    }

    setID(generateNewID('C'));
    if(!input.idValidation(id, 'C')){
      cout<<"No customer IDs are available. Customer was not added.\n";
      return;
    }

    ofstream file(getFileName());
    if(!file.is_open()){
      cout<<"Error creating the customer file. Customer was not added.\n";
      return;
    }
    file<<customerName<<"\n";
    file<<address<<"\n";
    file<<mobileNumber<<"\n";
    file<<birthday<<"\n";
    file<<email<<"\n";
    file<<"Customer ID # "<<id<<"\n";
    file.close();
    if(file.fail()){
      remove(getFileName().c_str());
      cout<<"Error saving the customer file. Customer was not added.\n";
      return;
    }

    if(!addToRecords(id, customerName, "Customer")){
      remove(getFileName().c_str());
      cout<<"Error updating the customer database. Customer was not added.\n";
      return;
    }
    cout<<"\nCustomer added successfully.\n";
    cout<<"Customer ID: "<<id<<"\n";
  }

  void showAllCustomers(){
    if(isListEmpty("Customer")){
      cout<<"No customers have been registered yet.\n";
      return;
    }
    displayList("Customer");
  }

  void showCustomer(){
    string customerID;
    if(isListEmpty("Customer")){
      cout<<"No customers have been registered yet.\n";
      return;
    }
    displayList("Customer");
    cout<<"Enter Customer ID to view (C-XXX), or 0 to go back: ";
    customerID=input.makeUppercase(input.readRequired("Customer ID is required."));
    while(customerID!="0" && (!input.idValidation(customerID, 'C') || !isIDinList(customerID, "Customer"))){
      cout<<"Customer ID not found. Please enter a valid ID from the list, or 0 to go back: ";
      customerID=input.makeUppercase(input.readRequired("Customer ID is required."));
    }
    if(customerID=="0") return;
    cout<<"\nCustomer found. Here are the details:\n";
    displayFile(customerID);
  }

  void deleteCustomer(){
    string customerID;
    if(isListEmpty("Customer")){
      cout<<"No customers have been registered yet.\n";
      return;
    }
    displayList("Customer");
    cout<<"Enter Customer ID to delete (C-XXX), or 0 to go back: ";
    customerID=input.makeUppercase(input.readRequired("Customer ID is required."));
    while(customerID!="0" && (!input.idValidation(customerID, 'C') || !isIDinList(customerID, "Customer"))){
      cout<<"Customer ID not found. Please enter a valid ID from the list, or 0 to go back: ";
      customerID=input.makeUppercase(input.readRequired("Customer ID is required."));
    }
    if(customerID=="0") return;

    cout<<"\nCustomer found. Here are the details:\n";
    displayFile(customerID);
    if(!input.confirmationValidation("WARNING: Are you sure you want to delete "+customerID+"?")){
      cout<<"Deletion cancelled.\n";
      return;
    }

    setID(customerID);
    if(!ifFileExists()){
      cout<<"Customer file is missing. No records were changed.\n";
      return;
    }
    if(!deleteFile()){
      cout<<"Error. Could not delete the customer file.\n";
      return;
    }
    if(!removeFileFromList(customerID, "Customer")){
      cout<<"Customer file was deleted, but the customer list could not be updated.\n";
      return;
    }
    cout<<"Successfully deleted "<<customerID<<". The ID will not be reused.\n";
  }

  private:
  string customerName, address, mobileNumber, birthday, email;
};

class Cinema: public Records{
  public:
  void addCinemaDetails() {
    string cinemaName, streetName, buildingName, barangayName, areaName, contactNumber, cinemaType, address;
    int capacity, numberOfRows, cinemaIndex, seatsPerRow;
    float ticketPrice;

    cout<<"\nCinema name: ";
    cinemaName=input.readRequired("Cinema name is required.");
    
    cout<<"Street: ";
    streetName=input.readRequired("Street is required.");

    cout<<"Building/subdivision: ";
    buildingName=input.readRequired("Building/subdivision is required.");

    cout<<"Barangay: ";
    barangayName=input.readRequired("Barangay is required.");

    cout<<"City/municipality: ";
    areaName=input.readRequired("City/municipality is required.");

    address = streetName + ", " + buildingName + ", " + barangayName + ", " + areaName;

    if (isCinemaRegistered("Cinema", cinemaName, address)) {
      cout<<cinemaName<<" is already registered. Cinema was not added.\n";
      return;
    }

    cout<<"Number of rows: ";
    while (!input.integerValidation(numberOfRows) || numberOfRows<=0 || numberOfRows>MAX_ROWS){
      cout<<"Invalid input. Please type a number from 1-26: ";
    }

    cout<<"Seats per row: ";
    while (!input.integerValidation(seatsPerRow) || seatsPerRow<=0 || seatsPerRow>MAX_SEATS){
      cout<<"Invalid input. Please type a number from 1-26: ";
    }
    
    capacity=numberOfRows*seatsPerRow;

    cout<<"Contact number: ";
    contactNumber=input.readLine();
    while(!input.contactNumberValidation(contactNumber)){ 
      if(contactNumber.empty()){
        cout<<"Contact number is required.\n";
        cout<<"Please try again: ";
      }
      else{
        cout << "Invalid input. Valid format is +63XXXXXXXXX (for landline numbers)\n";
        cout << "or +63XXXXXXXXXX (for mobile numbers): ";
      }
      contactNumber=input.readLine();
    }

    cout << "Add the cinema's ticket price: ";
    while (!input.floatValidation(ticketPrice) || ticketPrice<=0) {
      cout<<"Invalid input. Please type a positive number: ";
    }

    cout<<"Cinema type: ";
    getline(cin, cinemaType);
    cinemaIndex=input.cinemaTypeValidation(cinemaType);
    while(cinemaIndex==-1){
      cout<<"Invalid input. Valid cinema types are Regular, IMAX, IMAX with 3D, Digital Theater, ScreenX, Director's Club, and 4DX: ";
      getline(cin, cinemaType);
      cinemaIndex=input.cinemaTypeValidation(cinemaType);
    }

    setID(generateNewID('I'));
    ofstream file(getFileName());
    file<<cinemaName<<"\n";
    file<<address<<"\n";
    file<<"Number of rows: "<<numberOfRows<<"\n";
    file<<"Number of seats per row: "<<capacity/numberOfRows<<"\n";
    file<<"Capacity: "<<capacity<<"\n";
    file<<contactNumber<<"\n";
    file<<"Price: "<<ticketPrice<<"\n";
    file<<"Cinema type: "<<cinemaType<<"\n";
    file<<"Cinema Code # "<<id<<"\n";
    file.close();
    addToRecords(id, cinemaName, "Cinema");
    cout<<"\nCinema code: "<<id<<"\n";
  }

void displayAllCinemas() {
    if (isListEmpty("Cinema")) {
        cout<<"No cinemas added yet.\n";
        return;
    }

    displayList("Cinema");
}

void displayCinema() {
    string cinemaID;

    if (isListEmpty("Cinema")) {
        cout<<"No cinemas added yet.\n";
        return;
    }

    displayList("Cinema");

    cout<<"Enter Cinema ID to view: ";
    cinemaID = input.readRequired("Cinema ID is required.");
    cinemaID = input.makeUppercase(cinemaID);

    while (cinemaID != "0") {
        if (!input.idValidation(cinemaID, 'I')) {
            cout<<"Invalid input. Please follow the format (I-XXX).\n";
        }
        else if (!isIDinList(cinemaID, "Cinema")) {
            cout<<"Cinema "<<cinemaID<<" does not exist. Please choose from the list above.\n";
        }
        else break;

        cout<<"Enter Cinema ID to view, or 0 to go back: ";
        cinemaID=input.readRequired("Cinema ID is required.");
        cinemaID=input.makeUppercase(cinemaID);
    }
    if (cinemaID=="0") return;

    cout<<"\nCinema found. Here are the details:\n";
    displayFile(cinemaID);
}

void deleteCinema() {
    string cinemaID;

    if (isListEmpty("Cinema")) {
        cout<<"No cinemas added yet.\n";
        return;
    }

    displayList("Cinema");

    cout<<"Enter Cinema ID to delete: ";
    cinemaID=input.readRequired("Cinema ID is required.");
    cinemaID=input.makeUppercase(cinemaID);

    while (cinemaID != "0") {
        if (!input.idValidation(cinemaID, 'I')) {
            cout<<"Invalid input. Please follow the format (I-XXX).\n";
        }
        else if (!isIDinList(cinemaID, "Cinema")) {
            cout<<"Cinema "<<cinemaID<<" does not exist. Please choose from the list above.\n";
        }
        else break;

        cout<<"Enter Cinema ID to delete, or 0 to go back: ";
        cinemaID=input.readRequired("Cinema ID is required.");
        cinemaID=input.makeUppercase(cinemaID);
    }
    if (cinemaID=="0") return;

    cout<<"\nCinema found. Here are the details:\n";
    displayFile(cinemaID);

    if (!input.confirmationValidation("WARNING: Are you sure you want to delete " + cinemaID + "?")) {
        cout<<"Deletion cancelled.\n";
        return;
    }

    setID(cinemaID);
    if (removeFileFromList(cinemaID, "Cinema")) {
        deleteFile();
        cout<<"Successfully deleted "<<cinemaID<< ".\n";
    }
    else cout<<"Error. Failed to update the Cinema List.\n";
}
};

class Movie : public Records {
public:
  Movie() : Records() {}

  bool dateValidation(const string& date) {
    int month, day, year, currentYear, currentMonth, currentDay;

    if (date.length() != 10 || date[4] != '-' || date[7] != '-') return false;
    if (!input.digitCheckString(date.substr(0, 4)) || !input.digitCheckString(date.substr(5, 2)) ||
        !input.digitCheckString(date.substr(8, 2))) return false;

    year = stoi(date.substr(0, 4));
    month = stoi(date.substr(5, 2));
    day = stoi(date.substr(8, 2));

    if (year < 1900 || month < 1 || month > 12) return false;
    if (day < 1 || day > input.daysInMonth(month, year)) return false;

    input.getCurrentDate(currentYear, currentMonth, currentDay);
    if (year < currentYear) return false;
    if (year == currentYear && month < currentMonth) return false;
    if (year == currentYear && month == currentMonth && day < currentDay) return false;
    return true;
  }

  bool isMovieRegistered(const string& movieNameInput) {
    string line, listedName;
    int space;

    ifstream list("Movie List.txt");
    if (!list.is_open()) return false;

    while (getline(list, line)) {
      space = line.find(' ');
      if (space < 0) continue;
      listedName = line.substr(space + 1);

      if (input.makeUppercase(listedName) == input.makeUppercase(movieNameInput)) {
        list.close();
        return true;
      }
    }
    list.close();
    return false;
  }

  void addMovie() {
    string movieName, movieGenre, startDate, endDate, movieRating, mobileNumber, emailAddress, contactPerson;
    int ratingIndex, genreIndex;

    cout<<"\nMovie name: ";
    movieName=input.readRequired("Movie name is required.");

    if(isMovieRegistered(movieName)){
      cout<<movieName<<" is already registered. Movie was not added.\n";
      return;
    }

    cout<<"Genre (";
    for(int i=0; i<8; i++){
      cout<<movieGenres[i];
      if(i<7) cout<<", ";
    }
    cout<<"): ";
    movieGenre=input.readRequired("Genre is required.");
    genreIndex=input.genreValidation(movieGenre);
    while(genreIndex==-1){
      cout<<"Invalid input. Genre does not match available options (";
      for(int i=0; i<8; i++){
        cout<<movieGenres[i];
        if(i<7) cout<<", ";
      }
      cout<<"): ";
      movieGenre=input.readRequired("Genre is required.");
      genreIndex=input.genreValidation(movieGenre);
    }
    movieGenre=movieGenres[genreIndex];

    cout<<"Start date (YYYY-MM-DD): ";
    startDate=input.readRequired("Start date is required.");
    while(!dateValidation(startDate)){
      cout<<"Invalid input. Start date must be a valid future date in YYYY-MM-DD format: ";
      startDate=input.readRequired("Start date is required.");
    }

    cout<<"End date (YYYY-MM-DD): ";
    endDate=input.readRequired("End date is required.");
    while(!dateValidation(endDate) || endDate<startDate){
      if(!dateValidation(endDate)) cout<<"Invalid input. End date must be a valid future date in YYYY-MM-DD format: ";
      else cout<<"Invalid input. End date cannot be earlier than start date: ";
      endDate=input.readRequired("End date is required.");
    }

    cout<<"Age Rating (";
    for(int i=0; i<5; i++){
      cout<<movieRatings[i];
      if(i<4) cout<<", ";
    }
    cout<<"): ";
    movieRating=input.readRequired("Age rating is required.");
    ratingIndex=input.ratingValidation(movieRating);
    while(ratingIndex==-1){
      cout<<"Invalid input. Age rating does not match available options (";
      for(int i=0; i<5; i++){
        cout<<movieRatings[i];
        if(i<4) cout<<", ";
      }
      cout<<"): ";
      movieRating=input.readRequired("Age rating is required.");
      ratingIndex=input.ratingValidation(movieRating);
    }
    movieRating=movieRatings[ratingIndex];

    cout<<"Contact person: ";
    contactPerson=input.readRequired("Contact person is required.");

    cout<<"Mobile number (+639XXXXXXXXX): ";
    mobileNumber=input.readLine();
    while(!input.mobileNumberValidation(mobileNumber)){
      if(mobileNumber.empty()) cout<<"Invalid input. Mobile number is required in +639XXXXXXXXX format: ";
      else cout<<"Invalid input. Mobile number must follow the +639XXXXXXXXX format: ";
      mobileNumber=input.readLine();
    }

    cout<<"Email address: ";
    emailAddress=input.readLine();
    while(!input.emailValidation(emailAddress)){
      if(emailAddress.empty()) cout<<"Invalid input. Email address is required: ";
      else cout<<"Invalid input. Email address is not valid: ";
      emailAddress=input.readLine();
    }

    setID(generateNewID('M'));
    if(!input.idValidation(id, 'M')){
      cout<<"No movie IDs are available. Movie was not added.\n";
      return;
    }

    ofstream file(getFileName());
    file<<movieName<<endl;
    file<<movieGenre<<endl;
    file<<"Start date: "<<startDate<<endl;
    file<<"End date: "<<endDate<<endl;
    file<<"Rating: "<<movieRating<<endl;
    file<<contactPerson<<endl;
    file<<mobileNumber<<endl;
    file<<emailAddress<<endl;
    file<<"Movie ID # "<<id<<endl;
    file.close();

    addToRecords(id, movieName, "Movie");
    cout<<"\nMovie ID: "<<id<<"\n";
  }

  void displayAllMovies(){
    if(isListEmpty("Movie")){
      cout<<"No movies added yet.\n";
      return;
    }

    displayList("Movie");
  }

  void displayMovie(){
    string movieId;

    if(isListEmpty("Movie")){
      cout<<"No movies added yet.\n";
      return;
    }

    displayList("Movie");

    cout<<"Enter Movie ID to view: ";
    movieId=input.readRequired("Movie ID is required.");
    movieId=input.makeUppercase(movieId);

    while(movieId!="0"){
      if(!input.idValidation(movieId, 'M')) cout<<"Invalid input. Movie ID must follow the M-XXX format.\n";
      else if(!isIDinList(movieId, "Movie")) cout<<"Invalid input. Movie "<<movieId<<" does not exist, choose from the list above.\n";
      else break;

      cout<<"Enter Movie ID to view, or 0 to go back: ";
      movieId=input.readRequired("Movie ID is required.");
      movieId=input.makeUppercase(movieId);
    }
    if(movieId=="0") return;

    cout<<"\nMovie found. Here are the details:\n";
    displayFile(movieId);
  }

  void deleteMovie(){
    string movieId;

    if(isListEmpty("Movie")){
      cout<<"No movies added yet.\n";
      return;
    }

    displayList("Movie");

    cout<<"Enter Movie ID to delete: ";
    movieId=input.readRequired("Movie ID is required.");
    movieId=input.makeUppercase(movieId);

    while(movieId!="0"){
      if(!input.idValidation(movieId, 'M')) cout<<"Invalid input. Movie ID must follow the M-XXX format.\n";
      else if(!isIDinList(movieId, "Movie")) cout<<"Invalid input. Movie "<<movieId<<" does not exist, choose from the list above.\n";
      else break;

      cout<<"Enter Movie ID to delete, or 0 to go back: ";
      movieId=input.readRequired("Movie ID is required.");
      movieId=input.makeUppercase(movieId);
    }
    if(movieId=="0") return;

    cout<<"\nMovie found. Here are the details:\n";
    displayFile(movieId);

    if(!input.confirmationValidation("WARNING: Are you sure you want to delete "+movieId+"?")){
      cout<<"Deletion cancelled.\n";
      return;
    }

    setID(movieId);
    if(removeFileFromList(movieId, "Movie")){
      deleteFile();
      cout<<"Successfully deleted "<<movieId<<".\n";
    }
    else cout<<"Error. Failed to update the Movie List.\n";
  }
};

class Booking: public Records{
  public:
  Booking():Records(){
    rows=0;
    seatsPerRow=0;
    price=0;
    total=0;
  }

  void displayAllBookings(){
    if(isListEmpty("Booking")){
      cout<<"No bookings yet.\n";
      return;
    }
    
    displayList("Booking");
  }

  void displayBooking(){
    string bookingID;

    if(isListEmpty("Booking")){
      cout<<"No bookings yet.\n";
      return;
    }
    
    displayList("Booking");

    cout<<"Enter Booking ID to view: ";
    bookingID=input.readRequired("Booking ID is required.");
    bookingID=input.makeUppercase(bookingID);

    while(bookingID!="0"){
      if(!input.idValidation(bookingID, 'B')){
        cout<<"Invalid input. Please follow the format (B-XXX).\n";
      }
      else if(!isIDinList(bookingID,"Booking")){
        cout<<"Booking "<<bookingID<<" does not exist. Please choose from the list above.\n";
      }
      else break;

      cout<<"Enter Booking ID to view, or 0 to go back: ";
      bookingID=input.readRequired("Booking ID is required.");
      bookingID=input.makeUppercase(bookingID);
    }
    if(bookingID=="0") return;

    cout<<"\nBooking found. Here are the details:\n";
    displayFile(bookingID);
  }

  void updateSeatChart(){
    string cinemaCode;
    /*displayList("Movie");
    cout<<"Movie code (M-XXX), or 0 to go back: ";
    getline(cin, movieCode);
    movieCode=input.makeUppercase(movieCode);
    while(!input.idValidation(movieCode, 'M') || !isIDinList(movieCode, "Movie")){
      if(movieCode=="0") return;
      cout<<"Movie does not exist. Please enter a code from the list (or 0 to go back): ";
      getline(cin, movieCode);
      movieCode=input.makeUppercase(movieCode);
    }*/
  
    displayList("Cinema");
    cout<<"Cinema code (I-XXX), or 0 to go back: ";
    getline(cin, cinemaCode);
    cinemaCode=input.makeUppercase(cinemaCode);
    while(!input.idValidation(cinemaCode, 'I') || !isIDinList(cinemaCode, "Cinema")){
      if(cinemaCode=="0") return;
      cout<<"Cinema does not exist. Please enter a code from the list (or 0 to go back): ";
      getline(cin, cinemaCode);
      cinemaCode=input.makeUppercase(cinemaCode);
    }

    displaySeatChart(cinemaCode);
  }

  void displaySeatChart(string cinemaCode){
    int i, j, k, count, rowIndex, seatIndex;
    string line, ID, bookingMovie, bookingCinema, bookingSeats;
    string seatList[MAX_SEAT_LIST];

    ifstream cinemaFile(cinemaCode+".txt");
    getline(cinemaFile, cinemaName);
    while(getline(cinemaFile, line)){
      if(line.substr(0, 16)=="Number of rows: ") rows=stoi(line.substr(16));
      else if(line.substr(0, 25)=="Number of seats per row: ") seatsPerRow=stoi(line.substr(25));
      else if(line.substr(0, 7)=="Price: ") price=stof(line.substr(7));
    }
    cinemaFile.close();
    if(rows>MAX_ROWS) rows=MAX_ROWS;
    if(seatsPerRow>MAX_SEATS) seatsPerRow=MAX_SEATS;

    for(i=0; i<rows; i++){
      for(j=0; j<seatsPerRow; j++){
        seatChart[i][j]="[O]";
      }
    }

    ifstream list("Booking List.txt");

    while(list.is_open() && getline(list, line)){
      if(line.length()<5) continue;
      ID=line.substr(0, 5);

      bookingMovie=bookingCinema=bookingSeats="";
      ifstream file(ID+".txt");
      while(getline(file, line)){
        if(line.substr(0, 8)=="Cinema: ") bookingCinema=line.substr(8);
        else if(line.substr(0, 15)=="Seat number/s: ") bookingSeats=line.substr(15);
      }
      file.close();

      if(bookingCinema!=cinemaName) continue;

      count=input.splitSeats(bookingSeats, seatList, MAX_SEAT_LIST);
      for(k=0; k<count && k<MAX_SEAT_LIST; k++){
        rowIndex=seatList[k][0]-'A';
        seatIndex=stoi(seatList[k].substr(1))-1;
        if(rowIndex>=0 && rowIndex<rows && seatIndex>=0 && seatIndex<seatsPerRow){
          seatChart[rowIndex][seatIndex]="[X]";
        }
      }
    }
    list.close();

    cout<<"\nSeating chart for "<<cinemaName<<endl;
    cout<<"  ";
    for(j=0; j<seatsPerRow; j++){
      cout<<setw(2)<<j+1<<" ";
    }
    cout<<endl;
    for(i=0; i<rows; i++){
      cout<<(char)('A'+i)<<" ";
      for(j=0; j<seatsPerRow; j++){
        cout<<seatChart[i][j];
      }
      cout<<endl;
    }
  }

  void deleteBooking(){
    string bookingID;

    if(isListEmpty("Booking")){
      cout<<"No bookings yet.\n";
      return;
    }
    
    displayList("Booking");

    cout<<"Enter Booking ID to delete: ";
    bookingID=input.readRequired("Booking ID is required.");
    bookingID=input.makeUppercase(bookingID);

    while(bookingID!="0"){
      if(!input.idValidation(bookingID, 'B')){
        cout<<"Invalid input. Please follow the format (B-XXX).\n";
      }
      else if(!isIDinList(bookingID,"Booking")){
        cout<<"Booking "<<bookingID<<" does not exist. Please choose from the list above.\n";
      }
      else break;

      cout<<"Enter Booking ID to delete, or 0 to go back: ";
      bookingID=input.readRequired("Booking ID is required.");
      bookingID=input.makeUppercase(bookingID);
    }
    if(bookingID=="0") return;

    cout<<"\nBooking found. Here are the details:\n";
    displayFile(bookingID);

    if(!input.confirmationValidation("WARNING: Are you sure you want to delete "+bookingID+"?")){
      cout<<"Deletion cancelled.\n";
      return;
    }

    setID(bookingID);
    if(removeFileFromList(bookingID, "Booking")){
      deleteFile();
      cout<<"Successfully deleted "<<bookingID<<".\n";
    }
    else cout<<"Error. Failed to update the Booking List.\n";
  }

  bool checkAvailability(){
    int i, count, rowIndex, seatIndex;
    string seatList[MAX_SEAT_LIST];

    count=input.splitSeats(seats, seatList, MAX_SEAT_LIST);
    for(i=0; i<count && i<MAX_SEAT_LIST; i++){
      rowIndex=seatList[i][0]-'A';
      seatIndex=stoi(seatList[i].substr(1))-1;
      if(seatChart[rowIndex][seatIndex]=="[X]") return false;
    }
    return true;
  }

  float calculatePrice(string cinemaCode, string seats){
    string priceStr, line;
    string seatList[MAX_SEAT_LIST];
    float price, total=0;
    int count=0;

    ifstream file1(cinemaCode+".txt");
    if(!file1.is_open()) return -1;

    while(getline(file1, line)){
      if(line.substr(0, 7)=="Price: "){
        price=stof(line.substr(7));  
        break;                              
      }
    }
    file1.close();
    
    count=input.splitSeats(seats, seatList, MAX_SEAT_LIST); //only the number of seats is needed here
    total=count*price;

    return total;
  }

  void calculateTotalPayments(){
    float total=0;
    string line;

    if(isListEmpty("Booking")){
      cout<<"No bookings yet.\n";
      return;
    }

    ifstream file1("Booking List.txt");
    if(file1.is_open()){
      while(getline(file1, line)){
        if(line.length()<7) continue;
        total+=stof(line.substr(6));
      }
      file1.close();

      cout<<"Total payments made from the bookings: "<<fixed<<setprecision(2)<<total<<endl;
    }
    else cout<<"Error. No booking records accessed. "<<endl;
  }

  void displayOrder(bool available){
    cout<<"\nYour order:"<<endl;
    cout<<"Movie name: "<<movieName<<endl;
    cout<<"Cinema: "<<cinemaName<<endl;
    cout<<"Seat number/s: "<<seats<<endl;
    cout<<"Type of payment: "<<paymentType<<endl;
    if(available) cout<<"Total payment: "<<fixed<<setprecision(2)<<total<<endl;
    else cout<<"Total payment: NOT AVAILABLE"<<endl;
  }

  void getBooking(){
    string customerID, choice, name, movieID, cinemaID, line, cinemaCode, movieCode, totalStr;
    string seatList[MAX_SEAT_LIST];
    int paymentIndex, seatCount, lineNumber, comma, k, rowIndex, seatIndex;
    bool continueBooking=true;
    CustomerRecords customerRecords;

    if(isListEmpty("Movie")){
      cout<<"Error. No movies available yet.\n";
      return;
    }
    
    if(isListEmpty("Cinema")){
      cout<<"Error. No cinemas available yet.\n";
      return;
    }

    if(isListEmpty("Customer")){
      cout<<"Error. No customers are registered yet. Please add a customer first.\n";
      return;
    }

    cout<<"Enter your customer ID (C-XXX): ";
      getline(cin, customerID);
    customerID=input.makeUppercase(customerID);

    while(!input.idValidation(customerID, 'C') || !isIDinList(customerID, "Customer")){
      cout<<"Customer ID not found.\n";
      cout<<"[1] Try again\n";
      cout<<"[2] Add a new customer\n";
      cout<<"[0] Return to Home Page\n";
      cout<<"Select: ";
      getline(cin, choice);

      if(choice=="0") return;
      else if(choice=="2"){
        customerRecords.addCustomer();
      }
      else if(choice!="1") cout<<"Invalid input.\n";

      cout<<"Enter your customer ID (C-XXX): ";
      getline(cin, customerID);
      customerID=input.makeUppercase(customerID);
    }

    ifstream customerFile(customerID+".txt");
    lineNumber=0;
    while(getline(customerFile, line)){
      lineNumber++;
      if(lineNumber==1) customerName=line;
      else if(lineNumber==3) mobileNumber=line;
      else if(lineNumber==5) email=line;
    }
    customerFile.close();
    comma=customerName.find(", ");
    if(comma>=0) customerName=customerName.substr(comma+2)+" "+customerName.substr(0, comma);
    cout<<"Welcome "<<customerName<<"!\n";

    cout<<"Type of payment (Credit Card, GCash, PayPal): ";
    getline(cin, paymentType);
    paymentIndex=input.modeofPaymentValidation(paymentType);
    while(paymentIndex==-1){
      cout<<"Invalid input. Valid payment methods are Credit Card, GCash, and PayPal: ";
      getline(cin, paymentType);
      paymentIndex=input.modeofPaymentValidation(paymentType);
    }
    paymentType=paymentTypes[paymentIndex];

    do{
      displayList("Movie");
      cout<<"Movie code (M-XXX), or 0 to return: ";
      getline(cin, movieCode);
      movieCode=input.makeUppercase(movieCode);
      while(!input.idValidation(movieCode, 'M') || !isIDinList(movieCode, "Movie")){
        if(movieCode=="0") return;
        cout<<"Movie does not exist. Please choose from the list above (0 to go back): ";
        getline(cin, movieCode);
        movieCode=input.makeUppercase(movieCode);
      }
      
      ifstream movieFile(movieCode+".txt");
      getline(movieFile, movieName);
      movieFile.close();

      displayList("Cinema");
      cout<<"Cinema code (I-XXX), or 0 to return: ";
      getline(cin, cinemaCode);
      cinemaCode=input.makeUppercase(cinemaCode);
      while(!input.idValidation(cinemaCode, 'I') || !isIDinList(cinemaCode, "Cinema")){
        if(cinemaCode=="0") return;
        cout<<"Cinema does not exist. Please enter a code from the list (or 0 to go back): ";
        getline(cin, cinemaCode);
        cinemaCode=input.makeUppercase(cinemaCode);
      }
      
      ifstream cinemaFile(cinemaCode+".txt");
      getline(cinemaFile, cinemaName);
      cinemaFile.close();

      displaySeatChart(cinemaCode);

      cout<<"Seat number/s (Ex. A1, B2, C3): ";
      getline(cin, seats);
      while(!input.seatValidation(seats, rows, seatsPerRow)){
        cout<<"Please enter the seat number/s again (Ex. A1, B2, C3): ";
        getline(cin, seats);
      }
      seats=input.formatSeats(seats);

      setID(generateNewID('B'));
      if(!input.idValidation(id, 'B')){
        cout<<"No more bookings can be made.\n";
        return;
      }

      ofstream file(getFileName());
      file<<"Customer name: "<<customerName<<endl;
      file<<mobileNumber<<endl;
      file<<email<<endl;
      file<<"Type of payment: "<<paymentType<<endl;
      file<<"Movie name: "<<movieName<<endl;
      file<<"Cinema: "<<cinemaName<<endl;
      file<<"Seat number/s: "<<seats<<endl;
      file<<id<<endl;
      file.close();

      cout<<"\nYour booking ID is "<<id<<endl;

      if(checkAvailability()){
        total=calculatePrice(cinemaCode, seats);
        displayOrder(true);

        file.open(getFileName(), ios::app);
        file<<"Total payment: "<<fixed<<setprecision(2)<<total<<endl;
        file.close();
        
        ostringstream totalStr;
        totalStr<<fixed<<setprecision(2)<<total;  
        addToRecords(id, totalStr.str(), "Booking");
        continueBooking=input.confirmationValidation("Do you want to make another booking?");
      }
      else{
        displayOrder(false);
        continueBooking=input.confirmationValidation("Do you want to try again? ");
        if(!continueBooking) deleteFile();
      }
    }
    while(continueBooking);
  }

  private:
  string customerName, mobileNumber, email, paymentType, movieName, cinemaName, seats;
  int rows, seatsPerRow;
  float total, price;
  string seatChart[MAX_ROWS][MAX_SEATS];
};

class User{
  public:
  User(){}
  virtual void displayHomeMenu()=0;

  bool asktoContinue(){
    char x;
    cout<<"Do you want to add another entry? Y/N: ";
    cin>>x;
    cin.ignore(1000, '\n');

    while(x!='Y' && x!='y' && x!='N' && x!='n'){
      cout<<"Invalid input. Please enter only Y or N: ";
      cin>>x;
      cin.ignore(1000, '\n');
    }
    return (x=='Y' || x=='y');
  }

  protected:
  ValidationHelpers input;
};

class Manager: public User{
  public:
  Manager():User(){
    Password = 858;
  }

  bool managerAccess(){
    int attempts=3, inputCode;
    cout<<"Input a 3 digit password: ";
    while (!input.integerValidation(inputCode) || inputCode<100 || inputCode>999){
        cout<<"Invalid input. Please enter only 3 digits: ";
    }
    while (inputCode!=Password && attempts>0) {
        cout<<"Incorrect Password. Try again, you have " <<attempts<< " attempts left: ";
        while (!input.integerValidation(inputCode) || inputCode<100 || inputCode>999) {
            cout<<"Invalid input. Please enter only 3 digits: ";
        }
        attempts--;
    }
    if(inputCode==Password){
        cout<<"Entering manager portal."<<endl;
        return true;
    }
    return false;
  }

  void displayHomeMenu(){
    do{
    cout <<"============================================\n";
    cout <<"WELCOME MANAGER!\n";
    cout <<"[1] Movies\n";
    cout <<"[2] Cinemas\n";
    cout <<"[3] Bookings\n";
    cout <<"[4] Customers\n";
    cout <<"[0] Return to Home Page\n";
    cout <<"============================================\n";
    cout <<"Select your desired function: ";
    cin>>managerChoice;
  
    switch(managerChoice){
      case '1':{
        displayMovieMenu();
        break;
      }
      case '2':{
        displayCinemaMenu();
        break;
      }

      case '3':{
        displayBookingMenu();
        break;
      }

      case '4':{
        displayCustomerMenu();
        break;
      }

      case '0':{
        cout<<"Returning to Home Page.\n";
        return;
      }

      default:{
        cout<<"Invalid input. Please only enter an integer between 0-4: ";
        break;
      }
    }
    }
    while (managerChoice!='0');
  }
  // stuff from kyle's block 3 file

  // Start of Block 2
  void displayCinemaMenu() {
    char managerCinemaTaskChoice;
    Cinema cinema;
    cout<<"============================================\n";
    cout<<"CINEMAS\n";
    cout<<"[1] Add Cinema\n";
    cout<<"[2] Show Cinema\n";
    cout<<"[3] Show Cinemas\n";
    cout<<"[4] Delete Cinema\n";
    cout<<"[0] Return to Manager Menu\n";
    cout<<"============================================\n";
    cout<<"Select your desired function: ";
    cin>>managerCinemaTaskChoice;  
  
    switch (managerCinemaTaskChoice) {
      case '1': {
      cin.ignore(1000, '\n');
      cinema.addCinemaDetails();
      break;
      }
      
      case '2': {
      cin.ignore(1000, '\n');
      cinema.displayCinema();
      break;
      }
      
      case '3': {
      cin.ignore(1000, '\n');
      cinema.displayAllCinemas();
      break;
      }

      case '4': {
      cin.ignore(1000, '\n');
      cinema.deleteCinema();
      break;
      }
      
      case '0':
      break;
      
      default:
      cout << "\nInvalid option. Please try again.\n";
      break;
    }
  }
void displayMovieMenu(){
    char managerMovieTaskChoice;

    while(true){
      cout<<"============================================\n";
      cout<<"MOVIES\n";
      cout<<"[1] Add movie\n";
      cout<<"[2] Show movie\n";
      cout<<"[3] Show all movies\n";
      cout<<"[4] Delete movie\n";
      cout<<"[0] Return to Manager Menu\n";
      cout<<"============================================\n";
      cout<<"Select your desired function: ";
      cin>>managerMovieTaskChoice;
      cin.ignore(1000, '\n');

      switch(managerMovieTaskChoice){
        case '1':{
          Movie movie;
          movie.addMovie();
          break;
        }

        case '2':{
          Movie movie;
          movie.displayMovie();
          break;
        }

        case '3':{
          Movie movie;
          movie.displayAllMovies();
          break;
        }

        case '4':{
          Movie movie;
          movie.deleteMovie();
          break;
        }

        case '0':
        return;

        default:
        cout<<"\nInvalid input. Option must be between 0 and 4.\n";
        break;
      }
    }
  }

 void displayCustomerMenu(){
    char choice;
    CustomerRecords customers;
    while(true){
      cout<<"============================================\n";
      cout<<"CUSTOMERS\n";
      cout<<"[1] Add customer\n";
      cout<<"[2] Show customer\n";
      cout<<"[3] Show all customers\n";
      cout<<"[4] Delete customer\n";
      cout<<"[0] Return to Manager Menu\n";
      cout<<"============================================\n";
      cout<<"Select your desired function: ";
      cin>>choice;
      cin.ignore(1000, '\n');
      switch(choice){
        
        case '1': {
          cin.ignore(1000, '\n');
          customers.addCustomer();
          break;
        }
        
        case '2': {
          cin.ignore(1000, '\n');
          customers.showCustomer();
          break;
        }
        
        case '3': {
          cin.ignore(1000, '\n');
          customers.showAllCustomers();
          break;
        }
        
        case '4': {
          cin.ignore(1000, '\n');
          customers.deleteCustomer();
          break;
        }
        
        case '0':
        return;

        default:
        cout<<"\nInvalid input. Option must be between 0 and 4.\n";
        break;
      }
    }
  }

  void displayBookingMenu(){
    char managerBookingTaskChoice;
    Booking booking;

    do{
      cout<<"============================================\n";
      cout<<"BOOKINGS\n";
      cout<<"Navigate the homepage using keyboard input\n";
      cout<<"[1] Display a booking\n";
      cout<<"[2] Display all bookings\n";
      cout<<"[3] Delete a booking\n";
      cout<<"[4] View seating chart\n";
      cout<<"[5] Display total payments received\n";
      cout<<"[0] Return to Manager Menu\n";
      cout<<"============================================\n";
      cout<<"Select your desired function: ";
      cin>>managerBookingTaskChoice;

      switch(managerBookingTaskChoice){
        case '1':
        cin.ignore(1000, '\n');
        booking.displayBooking();
        break;

        case '2':
        cin.ignore(1000, '\n');
        booking.displayAllBookings();
        break;
        
        case '3':
        cin.ignore(1000, '\n');
        booking.deleteBooking();
        break;
        
        case '4':
        cin.ignore(1000, '\n');
        booking.updateSeatChart();
        break;
        
        case '5':
        booking.calculateTotalPayments();
        cin.ignore(1000, '\n');
        break;

        case '0':
        return;
        
        default:
        cout << "\nInvalid option. Please try again.\n";
        break;
      }
    }
    while(managerBookingTaskChoice!='0');
  }

  private:
  char managerChoice;
  int Password;
};

class Customer: public User{
  public:
  Customer():User(){}

  void displayHomeMenu(){
    do{
    cout<<"============================================\n";
    cout<<"WELCOME CUSTOMER!\n";
    cout<<"Navigate the homepage using keyboard input\n";
    cout<<"[1] Add a customer\n";
    cout<<"[2] Make a Booking\n";
    cout<<"[3] View List of Movies\n";
    cout<<"[0] Return to Home Page\n";
    cout<<"============================================\n";
    cout<<"Select your desired function: ";
    cin>>customerChoice;

    switch(customerChoice){
      case '1':{
        cin.ignore(1000, '\n');
        CustomerRecords customer;
        customer.addCustomer();
        break;
      }

      case '2':{
        cin.ignore(1000, '\n');
        Booking booking;
        booking.getBooking();
        break;
      }

      case '3':{
        Movie movie;
        movie.displayAllMovies();
        break;
      }

      case '0':{
        cout<<"Returning to Home Page.\n";
        return;
      }

      default:{
        cout<<"Invalid input. Please only enter an integer between 0-3: ";
        break;
      }
    }
    }
    while(customerChoice!='0');
  }

  string setNumber(){
    string mobileNumber;
    cout<<"Input mobile number (+63XXXXXXXXXXX): ";
    getline(cin, mobileNumber);
    while(!input.mobileNumberValidation(mobileNumber)){
      cout<<"Invalid input. Please follow the format (+63XXXXXXXXXX): ";
      getline(cin, mobileNumber);
    }
    return mobileNumber;
  }
  
  private:
  char customerChoice;
};
