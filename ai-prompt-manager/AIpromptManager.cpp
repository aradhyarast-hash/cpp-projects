#include <iostream>
#include <string>
#include <fstream>
#include <vector>
using namespace std;

struct prompt{
    int id;
    string title;
    string category;
    string content;
};

//1. add prompt
void add_prompt(vector<prompt> &promptfolder){
    static int count = 1;
    prompt p;
    p.id = count++;
    cin.ignore(); // to ignore the newline character left in the input buffer
    cout << "Enter the prompt title: ";
    getline(cin ,p.title);
    cout << "Enter the prompt category: ";
    getline(cin, p.category);
    cout << "Enter the prompt content: ";
    getline(cin, p.content);

    promptfolder.push_back(p);
}

//2. view prompts
void view_prompts(vector<prompt> &promptfolder){
    if(promptfolder.empty()){
        cout << "No prompts available." << endl;
        return;
    }   
    for(auto p : promptfolder){
        cout << "ID: " << p.id << endl;
        cout << "Title: " << p.title << endl;
        cout << "Category: " << p.category << endl;
        cout << "Content: " << p.content << endl;
        cout << "-----------------------------" << endl;
    }
}

//3. search prompt by category
void search_prompt(vector<prompt> &promptfolder, string category){
    bool found = false;
    cin.ignore(); // to ignore the newline character left in the input buffer
    for(auto &p: promptfolder){
        if(category == p.category){
            cout << "ID: " << p.id << endl;
            cout << "Title: " << p.title << endl;
            cout << "Category: " << p.category << endl;
            cout << "Content: " << p.content << endl;
            cout << "-----------------------------" << endl;
            found = true;
        }
    }
    if(!found){
        cout << "No prompts found in the category: " << category << endl;
    }
}

//4. delete prompt by id
void delete_prompt(vector<prompt> &promptfolder, int id){
    for(auto i = promptfolder.begin(); i != promptfolder.end(); ++i){
        if(id == i->id){
            promptfolder.erase(i);
            cout << "Prompt with ID " << id << " has been deleted." << endl;
            return;
        }
    }
}


//5. update prompt by id
void update_prompt(vector<prompt> &promptfolder, int id){
    for(auto &i : promptfolder){
        if(id == i.id){
            cin.ignore();
            cout << "Enter the new title: ";
            getline(cin, i.title);
            cout << "Enter the new category: ";
            getline(cin, i.category);
            cout << "Enter the new content: ";
            getline(cin, i.content);
            cout << "Prompt with ID " << id << " has been updated." << endl;
            return;
        }
    }
}

//6. save prompts to file
void save_prompt_to_file(vector<prompt> &promptfolder, string filename){
    ofstream file("prompts.txt");
    if(file.is_open()){
        for(auto &i: promptfolder){
            file << i.id << endl;
            file << i.title << endl;
            file << i.category << endl;
            file << i.content << endl;
        }
        cout << "Prompts have been saved to " << filename << endl;
    }
    else{
        cout << "Unable to open file." << endl;
    }
}

//*
void load_prompt_from_file(vector<prompt> &promptfolder){
    promptfolder.clear(); // clear existing prompts before loading from file
    ifstream file("prompts.txt");
    int idcount = 1; // to assign unique IDs to loaded prompts

    if(file.is_open()){
        string line;
        prompt p;
        while(getline(file, line)){
            p.id = stoi(line); // assign unique ID to each loaded prompt
            getline(file, p.title);
            getline(file, p.category);
            getline(file, p.content);

            promptfolder.push_back(p);
        }
        file.close();

        cout << "Prompts have been loaded from prompts.txt" << endl;
    }
    else{
        cout << "Unable to open file." << endl;
    }
}


void display_menu(){
    cout <<"1. ADD PROMPT"<<endl;
    cout <<"2. VIEW PROMPTS" <<endl;   
    cout <<"3. SEARCH PROMPT"<<endl;
    cout <<"4. DELETE PROMPT"<<endl;
    cout <<"5. UPDATE PROMPT"<<endl;
    cout <<"6. SAVE PROMPTS TO FILE"<<endl;
    cout <<"7. EXIT"<<endl;
}


int main(){

    int choice = 0;
    cout << "----------Welcome to the AI Prompt Manager!-----------" << endl;
    display_menu();

    vector<prompt> promptfolder;
    load_prompt_from_file(promptfolder);

    do{
        cout <<"enter your choice: ";
        cin >> choice;
        
        switch(choice){
            case(1):
                add_prompt(promptfolder);
                break;

            case(2):
                view_prompts(promptfolder);   
                break;

            case(3): {
                string cat;
                cout <<"enter the category you want to search: ";
                cin.ignore();
                getline(cin, cat);
                search_prompt(promptfolder, cat);
                break;
            }

            case(4): {
                int id;
                cout <<"enter the id of the prompt you want to delete: ";
               
                cin >> id;
                
                delete_prompt(promptfolder, id);
                break;
            }
            
            case(5): {
                cout<<"enter the id of the prompt you want to update: ";
                int ID;
                cin >> ID;
                cin.ignore();
                update_prompt(promptfolder, ID);
                break;
            }

            case(6):
                save_prompt_to_file(promptfolder, "prompts.txt");
                break;
            
            case(7):          // exit condition
                cout << "Exiting the AI Prompt Manager. THANKYOU!" << endl;
                return 0;
            
            default:
                cout << "Invalid choice!" << endl;
        }
    } while(choice != 7);
    
   return 0;
}