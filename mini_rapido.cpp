#include<iostream>
#include <vector>
#include <queue>
#include <unordered_map>
#include <cmath>
using namespace std;


enum RideStatus { REQUESTED, ACCEPTED, IN_PROGRESS, COMPLETED };
class user{

    private:
    string name;

    public:
    user() {}
    user(string name_){
    name=name_;
    };

};

class driver{

    private:
    string name;
    string vehicle_name;
    string vehicle_no;
    pair<int,int> location;
    bool driver_status=true;

    public:
    driver() {}

    driver(string name_,string veh,string veh_no,int x,int y){
        name=name_;
        vehicle_name=veh;
        vehicle_no=veh_no;
        location.first=x;
        location.second=y;

    };
    pair<int,int> getLocation() {
        return location;
    }

    bool isAvailable() {
        // You'll want to set this to true in the constructor initially!
        return driver_status; 
    }

    void update_location(pair<int,int> loc){
        location.first=loc.first;
        location.second=loc.second;
    }
    void update_status(bool k){
        driver_status=k;
    }

};

class ride{

    private:

     pair<int,int> pickup;
     pair<int,int> drop;
     double money;
     RideStatus ride_status;
     string user_name;
     string rider_name;
     double ride_distance;

    public:
    ride() {}

    ride(string user_nam,string rider_nam,pair<int,int> picku,pair<int,int> dro){
        user_name=user_nam;
        rider_name=rider_nam;
        pickup=picku;
        drop=dro;
        ride_status=ACCEPTED;
        money=0;
        ride_distance=0;


    }
    void complete_trip(double dis){
        ride_status=COMPLETED;
        ride_distance=dis;
        money=5*ride_distance;
    }
    
    pair<double,double> getbill(){
        return {money,ride_distance};
    }
    string get_name(){
        return user_name;
    }
    void get_details(){
        cout<< "fare is "<<money<<endl;

        cout<<"distance is "<<ride_distance<<endl;
    }

};

class ride_manager{

    private:
    unordered_map<string,user> users_db;
    unordered_map<string,driver> driver_db;
    vector<ride> ride_history;


    struct DriverDistance 
    {
    string driver_name;
    double distance;
    };

    double calculateDistance(pair<int,int> p1, pair<int,int> p2) 
    {
    // Formula: d = sqrt((x2 - x1)^2 + (y2 - y1)^2)
    double d=sqrt(pow((p2.first - p1.first),2) + pow((p2.second - p1.second),2));
    return d;
    }

    struct CompareDistance 
    {
    bool operator()(const DriverDistance& d1, const DriverDistance& d2) {
        
     return d1.distance>d2.distance;

    }
    };

    public:
    
    void create_user(string name){
        users_db[name]=user(name);

    }
    void create_driver(string name_,string veh,string veh_no,int x,int y){
        driver_db[name_]=driver(name_,veh,veh_no,x,y);
    }

    string find_nearest_driver(pair<int,int> pickup){
        
        priority_queue<DriverDistance, vector<DriverDistance>, CompareDistance> minHeap;
        
        for(auto& pair : driver_db){
            driver current_driver= pair.second;

            if(current_driver.isAvailable()==true){
               double dis= calculateDistance(current_driver.getLocation(),pickup);
               minHeap.push({pair.first, dis});
            }

        }

        if(!minHeap.empty()){
         return minHeap.top().driver_name;
        }

        return "no drivers available";
    }

    void book_ride(string user_name,pair<int,int> pickup,pair<int,int>drop){
        if(users_db.find(user_name)==users_db.end()){
            cout<<"Create an account first!!"<<endl;
        }else{

        cout << "\n--- Booking Ride for " << user_name << " ---" << endl;

        string best_driver=find_nearest_driver(pickup);

        if(best_driver=="no drivers available"){
            cout<<"no drivers available"<<endl;
        }else{
         cout<< "the driver is "<< best_driver<<endl;

         ride current_trip (user_name,best_driver,pickup,drop);

         driver_db[best_driver].update_status(false);

         current_trip.complete_trip(calculateDistance(pickup,drop));

         ride_history.push_back(current_trip);

         cout<<"trip distance "<< current_trip.getbill().second<<endl;
         cout<<"trip fare "<<current_trip.getbill().first<<endl;

         driver_db[best_driver].update_location(drop);

         driver_db[best_driver].update_status(true);
        };

    }
    };

    void show_ride_history(string user_name){
        bool found = false;
        for(auto &r: ride_history){
            if(r.get_name()==user_name){
                r.get_details();
                found=true;
            }
        }
        if(!found){
            cout<<"No rides found for user "<<user_name<<endl;
        }
    }
   
};

int main() {
    ride_manager rapido;

    cout << "=== REGISTERING USERS ===" << endl;
    rapido.create_user("Sreekar");
    rapido.create_user("Anjali");

    cout << "\n=== REGISTERING DRIVERS ===" << endl;
    rapido.create_driver("Driver_A", "Activa", "TS091234", 10, 10);
    rapido.create_driver("Driver_B", "Swift",  "TS085678", 2, 2);
    rapido.create_driver("Driver_C", "Auto",   "TS079012", 5, 5);

    cout << "\n=== EDGE CASE: Unregistered user tries to book ===" << endl;
    rapido.book_ride("RandomGuy", {0,0}, {5,5});

    cout << "\n=== RIDE 1: Sreekar books from (0,0) to (10,10) ===" << endl;
    // Driver_B at (2,2) should be nearest to (0,0)
    rapido.book_ride("Sreekar", {0,0}, {10,10});

    cout << "\n=== RIDE 2: Anjali books from (1,1) to (6,6) ===" << endl;
    // Driver_B moved to (10,10) after ride 1
    // Now Driver_C at (5,5) should be nearest to (1,1)
    rapido.book_ride("Anjali", {1,1}, {6,6});

    cout << "\n=== RIDE 3: Sreekar books again from (8,8) to (3,3) ===" << endl;
    rapido.book_ride("Sreekar", {8,8}, {3,3});

    cout << "\n=== RIDE HISTORY: Sreekar ===" << endl;
    rapido.show_ride_history("Sreekar");

    cout << "\n=== RIDE HISTORY: Anjali ===" << endl;
    rapido.show_ride_history("Anjali");

    cout << "\n=== EDGE CASE: History for user with no rides ===" << endl;
    rapido.show_ride_history("Ravi");

    return 0;
}