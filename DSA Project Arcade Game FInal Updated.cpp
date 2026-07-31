// Arsalan Yasin
// S2024266023
#include <iostream>
using namespace std;
class Machine {
	public:
		int id;
		string gametype;
		int tokenType;
		string status;
		Machine* next;
		
		Machine (int i, string gt, int t, string s) {
			id = i;
			tokenType = t;
			gametype = gt;
			status = s;
			next = nullptr;
		}
		void set_next (Machine* n) { next = n; }
		Machine* get_next () { return next; }
};

class Session {
	public:
	    string player;
	    int machineID, duration, prio;
	    Session* next;
	    
	    Session(string p, int MID, int d) {
	    	duration = d;
	    	machineID = MID;
			player = p; 
	        next = nullptr;
	    }
	    void set_next(Session* n) { next = n; }
		Session* get_next() { return next; }
};

class Stack {
	Session* top;
	public:
		Stack () {
			top = NULL;
		}
		bool is_empty() {
			return (top == NULL);
		}
 		void push (Session* s) {
	        s -> set_next(top);
	        top = s;
    	}
	
	    void pop() {
	        if (!is_empty()) {
	            Session* temp = top;
	            top = top -> get_next();
	            delete temp;
	        }
	    }
		void display() {
		    if (is_empty()) {
		        cout << "Session History is empty" << endl;
		        return;
		    }
		    Session* temp = top;
		    cout << "Session History: " << endl;
		    while (temp != NULL) {
		        cout << "Player: " << temp -> player << ", Machine ID: " << temp -> machineID
		             << ", Duration: " << temp -> duration  << " Mins"<< endl;
		        temp = temp -> get_next();
		    }
	    }
};
class TokenReq {
	public:
		int duration;
		int priority;
		string gametype;
		string player;
		TokenReq* next;
	
		TokenReq (int d, string gt, int p, string play) {
			duration = d;
			priority = p;
			gametype = gt;
			player = play;
			next = nullptr;
		}
		void set_next (TokenReq* n) { next = n; }
		TokenReq* get_next() { return next; }
};

class Queue {
	TokenReq* front;
	public:
		Queue () {
			front = NULL;
		}
		bool is_empty () {
			return (front == NULL);
		}
		void enqueue (TokenReq *r) {
			if (is_empty() || r -> priority > front -> priority) {
				r -> set_next(front);
				front = r;
			}
			else {
				TokenReq *temp = front;
				while (temp -> get_next() != NULL && temp -> get_next() -> priority >= r -> priority) 
					temp = temp -> get_next();
				r -> set_next(temp -> get_next());
				temp -> set_next(r);
			}
		}
		TokenReq* dequeue () {
			if (is_empty()) {
				return NULL;
			}
			TokenReq* temp = front;
			front = front -> get_next();
			temp -> set_next(NULL);
			return temp;
		}
		void display () {
			if (is_empty()) {
				cout << "Queue is empty, nothing to display!!" << endl;
				return;
			}
			TokenReq* temp = front;
			while (temp) {
				cout <<  (temp -> priority == 1? "High Priority (VIP): " : "Regular: ") << temp -> player
				<< " - " << temp -> gametype << " - " << temp -> duration << " Minutes" << endl;
				temp = temp -> get_next();
			}
		}
		
}; 

class Tree_Node {
    string zone;
    Machine* head;
    Tree_Node* left, *right; 

	public:
	    Tree_Node(string z) {
	        zone = z;
	        head = NULL;
	        left = right = NULL;
	    }
	
	    string get_zone() { return zone; }
	    Machine* get_head() { return head; }
	
	    Tree_Node* get_left() { return left; }
	    Tree_Node* get_right() { return right; }
	
	    void set_left(Tree_Node* l) { left = l; }
	    void set_right(Tree_Node* r) { right = r; }
	
	    void add_Machine(int id, string gt, int token, string s) {
	        Machine* m = new Machine(id, gt, token, s);
	        m -> set_next(head);
	        head = m;
	    }
	
	    void Gamelist(string t) {
	        Machine* temp = head;
	        int i = 1;
	        while (temp) {
	            if (temp -> gametype == t) {
	                cout << "----- Machine #" << i << " -----" << endl;
	                cout << "Machine ID: " << temp -> id << endl;
	                cout << "Status: " << temp -> status << endl;
	                cout << "Tokens: " << temp -> tokenType << endl;
	                i++;
	            }
	            temp = temp -> get_next();
	        }
	    }
};

class Tree {
    Tree_Node* root;
    Tree_Node* insert(Tree_Node* n, string z) {
		    if (n == nullptr) {
		        return new Tree_Node(z);
		    }
		    if (z < n -> get_zone()) {
		        Tree_Node* leftChild = insert(n -> get_left(), z);
		        n -> set_left(leftChild);
		    } 
		    else if (z > n -> get_zone()) {
		        Tree_Node* rightChild = insert(n -> get_right(), z);
		        n -> set_right(rightChild);
		    }
		    return n;
		}

	public:
		bool given = false;
	    Tree() { root = nullptr; }
	    
	    Tree_Node* get_root() { return root; }
	    void set_root(Tree_Node* r) { root = r; }
	
	    void addzone(string z) {
	        root = insert(root, z);
	    }
	    
	    bool Typelist(Tree_Node* n, string gt) {
	        if (n == nullptr) 
				return false;
	        bool found_left = Typelist(n -> get_left(), gt);
	
	        Machine* temp = n -> get_head();
			bool found = false;
			while (temp) {
			    if (temp -> gametype == gt) {
			        found = true;
			        break;
			    }
			    temp = temp -> get_next();
			}
			if (found) {
			    cout << "Zone: " << n -> get_zone() << endl;
			    n -> Gamelist(gt);
			}
	        bool found_right = Typelist(n -> get_right(), gt);
	        	return found || found_right || found_left;
	    }
	    
	    void display_status(Tree_Node* n) {
	        if (n == NULL) 
				return;
	
	        display_status(n -> get_left());
	        int avail = 0, use = 0;
	        Machine* temp = n -> get_head();
	        while (temp) {
	            if (temp -> status == "Available") 
					avail++;
	            else if (temp -> status == "In Use") 
					use++;
	            temp = temp -> get_next();
	        }
	        cout << "Zone: " << n -> get_zone() << " | Available: " << avail << ", In Use: " << use << endl;	
	        display_status(n -> get_right());
	    }
	    
	    Tree_Node* findzone(Tree_Node* n, string name) {
	        if (n == nullptr) 
				return nullptr;
	        if (n -> get_zone() == name) 
				return n;
	
	        if (name < n -> get_zone()) 
	            return findzone(n -> get_left(), name);
	        else 
	            return findzone(n -> get_right(), name);
	    }
	    
	    Tree_Node* assign_machine(Tree_Node* node, TokenReq* req, Stack &stk) {
	        if (!node || given) 
				return nullptr;
					
	        Tree_Node* found = assign_machine(node -> get_left(), req, stk);
		  	  if (found) 
				return found;
					
			Machine* m = node -> get_head();
		        while (m) {
				    if (m -> gametype == req -> gametype && m -> status == "Available") {
				        m -> status = "In Use";
				        stk.push(new Session(req -> player, m -> id, req -> duration));
				        cout << "Assigned: " << req -> player << " | Machine ID: " << m -> id 
							<< " | Zone: " << node -> get_zone() << endl;
			                given = true;
			                return node;
			            }
			            m = m -> get_next();
				}			
			    return assign_machine(node -> get_right(), req, stk);				
			}				
};
int main() {
    Tree arcade;
    Queue q;
    Stack stk;
    string gameType, player;     
	int duration, priority, machineID, choice;
	        
    arcade.addzone("Classic Games");
    arcade.addzone("Online FPS");
    arcade.addzone("Offline Action");
	
    Tree_Node* old = arcade.findzone(arcade.get_root(), "Classic Games");
    Tree_Node* online = arcade.findzone(arcade.get_root(), "Online FPS");
    Tree_Node* action = arcade.findzone(arcade.get_root(), "Offline Action");
	
	
	    old -> add_Machine(10, "Pac Man", 1, "Available");
	    old -> add_Machine(11, "Donkey Kong", 1, "In Use");
	    online -> add_Machine(57, "Counter-Strike", 3, "Available");
	    online -> add_Machine(94, "Standoff", 3, "Available");
	    action -> add_Machine(29, "Half-life", 2, "In Use");
	    action -> add_Machine(60, "Half-life 2", 2, "Available");
		
	    while (true) {
	    	cout << endl;
	        cout << "--------- Game Arcade Token & Session Management System ---------" << endl;
	        cout << "1. View Machines by Game Type" << endl;
	        cout << "2. Display Machine Status" << endl;
	        cout << "3. Add Token Request" << endl;
	        cout << "4. Process Token Request" << endl;
	        cout << "5. Display Token Request Queue" << endl;
	        cout << "6. Start Game Session" << endl;
	        cout << "7. Cancel Last Session" << endl;
	        cout << "8. Display Session History" << endl;
	        cout << "9. For Head Admin Access (Authorized Personnel Only)" << endl;
	        cout << "0. Exit" << endl; 
	        cout << "Enter your choice: ";
	        cin >> choice;
			
			if (choice == 0) {
				cout << "Exiting the system..." << endl;
	            return 0;
			}			
	        switch (choice) {
	            case 1:
	            	cin.ignore();
	                cout << "Enter Game Type: ";
	                getline (cin, gameType);
	                if (!arcade.Typelist(arcade.get_root(), gameType))	
	                	cout << "No machine named " << gameType << " was found!!" << endl;
	                break;
	            case 2:
	                arcade.display_status(arcade.get_root()); 
			        break;
	            case 3:
	            	cin.ignore();
	                cout << "Enter Player Name: ";
	                getline (cin, player);
	                cout << "Enter Game Type: ";
	                getline (cin, gameType);
	                cout << "Enter Duration (minutes): ";
	                cin >> duration;
	                cout << "Enter Priority (0 for regular, 1 for Premium (VIP)): ";
	                cin >> priority;
	                q.enqueue(new TokenReq(duration, gameType, priority, player));
	                cout << "Request added Successfully!!" << endl;
	                break;
	            case 4: {	             	            
		                if (q.is_empty()) {
					    	cout << "Queue is empty!" << endl;
					        break;
					    }
					    cout << "Processing top request..." << endl;					
					    TokenReq* req = q.dequeue();
						
						arcade.given = false;		    
					    arcade.assign_machine(arcade.get_root(), req, stk);	
						if (!arcade.given) {	
							cout << "No available machine found for " << req -> player << " (" << req -> gametype << ")" << endl;
						}				    					
					    delete req;					 
	                	break;
				}
	            case 5:
	                q.display();
	                break;
	            case 6:
	            	cin.ignore();
	                cout << "Enter Player Name: ";
	                getline (cin, player);
	                cout << "Enter Machine ID: ";
	                cin >> machineID;
	                cout << "Enter Duration: ";
	                cin >> duration;
	                stk.push(new Session(player, machineID, duration));
	                cout << "Game Session started Successfully!!" << endl;
	                break;
	            case 7:
	                cout << "Cancelling last session..." << endl;
	                stk.pop();
	                break;
	            case 8:
	                stk.display();
	                break;
	        	case 9: {
	        		int choice2, id2, mach, token2;
	        		string pass, zone_name;
	        		cin.ignore();
	        		cout << "Enter password: ";
	        		getline (cin, pass);
	        		if (pass == "Arsalan2004") {
	        			cout << "------- Welcome Head Admin --------" << endl;
	        			do {
	        				cout << endl;
	        				cout << "------- Head Admin Menu --------" << endl;
	        				cout << "1. Add More Machines" << endl;
	        				cout << "2. Add More Zones" << endl;
	        				cout << "0. Exit" << endl;
	        				cout << "Enter choice: ";
	        				cin >> choice2;
	        				
	        				if (choice2 == 0) {
	        					cout << "Goodbye Admin!!" << endl;
	        					break;
							}
							switch (choice2) {
								case 1: {
									cout << "Enter the name of zone to add machine into: ";
									cin >> zone_name;
									Tree_Node *n = arcade.findzone(arcade.get_root(), zone_name);
									if (n) {
										cout << "Enter Machine ID: ";
										cin >> id2;
										cout << "Enter the token capacity: ";
										cin >> token2;
										n -> add_Machine(id2, n -> get_zone(), token2, "Coming soon");
										cout << "Machine Added Successfully!!" << endl;
									}
									else {
										cout << "Zone doesnt exist!!" << endl;
									}
									break;
								}
								case 2: {							
									cout << "Enter the name of zone: ";
									cin >> zone_name;
									arcade.addzone(zone_name);
									break;
								}
							}
						} while (choice2 != 0);
					}
					else {
						cout << "Invalid password!!" << endl;
					}
					break;
				}
	            default:
	                cout << "Invalid choice!" << endl;
	                break;
	        }
	    }
	    return 0;
}
