// 11127112 莊沛儒 11127133 陳乙菁
// 任務一二未排版
# include <iostream>
# include <fstream>
# include <string>
# include <vector>
# include <iomanip>
using namespace std;

typedef struct jT{
    int number;
    string Name;
    string Type1;
    int HP;
    int Attack;
    int Defense;
} jobType ; // vector structure

struct treenode {
    vector<jobType> jtt ;
    treenode *leftnext;
    treenode *rightnext;
}; // store point tree
typedef treenode* TreeNode;

class Heap{
    private:
        int sizejtr = 0;

        void Getsize( vector<jobType> jtr){
            sizejtr = jtr.size();
        }

        void HeapRebuild( vector<jobType> & jtr, int root ){
            int child = 2*root + 1; // left child
            if( child < sizejtr ){
                int rightChild = child + 1; // the rightchild of root 
                if((rightChild < sizejtr)&&(jtr[rightChild].HP > jtr[child].HP))  child = rightChild; // find the larger child
                if(jtr[root].HP < jtr[child].HP){ // compare root and child
                    jobType temp;
                    temp = jtr.at(root); // change
                    jtr[root] = jtr[child];
                    jtr.at(child) = temp;
                    HeapRebuild(jtr,child); // make subtree into a tree 
                }
            }
        }

    public:
    void MaxHeapTransform( vector<jobType> jtr ){
        Getsize(jtr); // get vector size
        int j ;
        if( (sizejtr-1)%2 == 0 ) j = (sizejtr-1)/2 -1; // find the first parent of last child node 
        else  j = (sizejtr-1)/2;
        for(  ; j>=0 ; j-- ){
            HeapRebuild(jtr, j); // trickle down
        }
        printvector(jtr);
        int h = 0; // the height of tree
         h = HeapHeight();
        int leftestnode = 1;
        for( int i = 1 ; i <= h-1 ; i++ ){
            leftestnode = leftestnode * 2; // the leftestnode is equal to 2^n - 1
        }
        leftestnode = leftestnode - 1;

        string s="",ss=""; // print leftmost 
        cout << "Leftmost node:\n" ;
        cout << "\t" << left << setw(8)<<"#"<< left<< setw(32)<<"Name"<< left << setw(16) <<"Type 1"<<left << setw(8)<<"HP"<<left << setw(8)<<"Attack"<<left << setw(8)<<"Defense" << endl ;
        if(leftestnode <=9 && leftestnode >= 1 ){
            s = " "+ to_string(leftestnode);
            ss = "["+s+"]";
        }
        else{
            s = to_string(leftestnode);
            ss = "["+s+"]";
        }
        cout << left<< setw(8) << ss << left << setw(8)<<jtr[leftestnode].number << left << setw(32) <<  jtr[leftestnode].Name << left << setw(16)  << jtr[leftestnode].Type1 << left << setw(8)
                     << jtr[leftestnode].HP << left << setw(8) << jtr[leftestnode].Attack << left << setw(8)  << jtr[leftestnode].Defense << "\n" ;
        s = "",ss="";
        cout << "Bottom:\n"; // print bottom
        cout << "\t"<<left << setw(8) << "#"<< left<< setw(32)<<"Name"<< left << setw(16) <<"Type 1"<<left << setw(8)<<"HP"<<left << setw(8)<<"Attack"<<left << setw(8)<<"Defense" << endl ;
        if(sizejtr-1 <=9 && sizejtr-1 >= 1 ){
            s = " "+ to_string(sizejtr-1);
            ss = "["+s+"]";
        }
        else{
            s = to_string(sizejtr-1);
            ss = "["+s+"]";
        }
        cout << left<< setw(8) << ss << left << setw(8) << jtr[sizejtr-1].number << setw(32) <<  jtr[sizejtr-1].Name << setw(16)  << jtr[sizejtr-1].Type1 << setw(8)
                     << jtr[sizejtr-1].HP << setw(8)  << jtr[sizejtr-1].Attack << setw(8)  << jtr[sizejtr-1].Defense << "\n" ;
    }

    int HeapHeight(){
        int height = 0;
        int temp = sizejtr;
        while( temp != 0 ){
            temp = temp/2;
            height += 1;
        }// find height = 2^n
        cout << "HP heap hight = " << height << endl;

        return height;
    }

    void printvector(vector<jobType> jtr){ // print all data
            string s = "",ss="";
            cout << "\t"<<left << setw(8) << "#"<< left<< setw(32)<<"Name"<< left << setw(16) <<"Type 1"<<left << setw(8)<<"HP"<<left << setw(8)<<"Attack"<<left << setw(8)<<"Defense" << endl ;
            for( int i = 0; i <= 9; i++ ){
                s = " "+ to_string(i);
                ss = "["+s+"]";
                cout << left<< setw(8) << ss << left << setw(8) << jtr[i].number << setw(32) <<  jtr[i].Name << setw(16)  << jtr[i].Type1 << setw(8)
                     << jtr[i].HP << setw(8)  << jtr[i].Attack << setw(8)  << jtr[i].Defense << "\n" ;
                s = "";
                ss = "";
            }
            for( int i = 11; i < jtr.size()+1; i++ ){
                s = to_string(i-1);
                ss = "["+s+"]";
                cout << left<< setw(8) << ss << left << setw(8) << jtr[i-1].number << setw(32) <<  jtr[i-1].Name << setw(16)  << jtr[i-1].Type1 << setw(8)
                     << jtr[i-1].HP << setw(8)  << jtr[i-1].Attack << setw(8)  << jtr[i-1].Defense << "\n" ;
                s = "";
                ss = "";
            }
        }
};

class Tree{
    private:
        vector<jobType> jtr ; // store input data
        TreeNode HPtree ; // store tree

        void printtree( TreeNode printtree ){ // print leftmost or rightmost tree
            string s="",ss="";
            for( int i = 0; i < printtree->jtt.size(); i++ ){
                for(int j = 0; j < jtr.size(); j++){
                    if(jtr[j].Name==printtree->jtt[i].Name){
                        s = to_string(j+1);
                        ss = "["+s+"]";
                    }
                }
                cout << left<< setw(8) << ss << left << setw(8) << printtree -> jtt[i].number << setw(32) <<  printtree ->jtt[i].Name << setw(16)  << printtree ->jtt[i].Type1 << setw(8)
                     << printtree ->jtt[i].HP << setw(8)  <<printtree ->jtt[i].Attack << setw(8)  << printtree ->jtt[i].Defense << "\n" ;
                s = "",ss="";
            }
        }

        void deletenode( TreeNode node){ // delete every node in tree
            if( node == NULL ) return;

            deletenode( node -> leftnext);
            deletenode( node -> rightnext);
            node->jtt.clear();
            delete node;
            node = NULL ;
        }

    public:
        
        ~Tree(){  // destructor
            if(!jtr.empty()) jtr.clear();
            if(HPtree != NULL ){  // delete hole graduate tree
                deletenode(HPtree);
                delete HPtree;
                HPtree = NULL ;
            }
        }

        bool load(string filename){  // load the file from input.txt
            string input_string;  // reading a sting
            string s;
            int total_data = 0; // the total number of all data
            fstream inputdata;
            jT storeoneinput ;
            if(!jtr.empty()){ // clear up
                jtr.clear();
            }

            inputdata.open(filename); // open a txt.

            if( inputdata.is_open()){  // if open the file is success
                getline(inputdata,input_string);
                while(!inputdata.eof()) {  // while didn't reach the end of file
                    getline(inputdata,input_string);
                    
                    if(!inputdata.fail()){  // if inputdata has thing
                        int string_length = input_string.length();
                        int t = 0;
                        for( int i = 1 ; i <= 14 ; i++ ){
                            string ss = "";
                            while( input_string[t]!= '\t' && t <= string_length ){
                                ss = ss + input_string[t];
                                t = t + 1;
                            }
                            t+=1;

                            if( i == 1){
                                int string_length = ss.length();
                                 for( int i = 0 ; i < string_length ; i++ ){
                                     if( (int) ss[i] >= '0' && (int)ss[i] <= '9' ) s = s + ss[i];
                                 }
                                
                                int num = stoi(s);
                                storeoneinput.number = num;
                            }
                            else if ( i == 2 ){
                                storeoneinput.Name = ss;
                            }
                            else if ( i == 3 ){
                                storeoneinput.Type1 = ss;
                            }
                            else if ( i == 6 ){
                                int string_length = ss.length();
                                 for( int i = 0 ; i < string_length ; i++ )
                                     if( (int) ss[i] >= '0' && (int)ss[i] <= '9' ) s = s + ss[i];
                                int num = stoi(s);
                                storeoneinput.HP = num;
                              }
                            else if ( i == 7 ){
                            int string_length = ss.length();
                             for( int i = 0 ; i < string_length ; i++ )
                                if( (int) ss[i] >= '0' && (int)ss[i] <= '9' ) s = s + ss[i];
                            int num = stoi(s);
                            storeoneinput.Attack = num;
                          }
                          else if ( i == 8){
                            int string_length = ss.length();
                            for( int i = 0 ; i < string_length ; i++ )
                               if( (int) ss[i] >= '0' && (int)ss[i] <= '9' ) s = s + ss[i];
                            int num = stoi(s);
                            storeoneinput.Defense = num;
                          }
                          s = "";
                        }
                        jtr.push_back(storeoneinput) ;
                        total_data++;
                    }
                }
                inputdata.close();
                return true;
            }
            else {
                cout << "### " << filename << " does not exist! ###"<< endl;
                return false;
            }

        }// load

        void printvector(){ // print all input data which store in vector
            string s="",ss="";
            cout << "\t"<<left << setw(8) << "#"<< left<< setw(32)<<"Name"<< left << setw(16) <<"Type 1"<<left << setw(8)<<"HP"<<left << setw(8)<<"Attack"<<left << setw(8)<<"Defense" << endl ;
            for( int i = 0; i <= 8; i++ ){
               s = " "+ to_string(i+1);
                ss = "["+s+"]";
                cout << left<< setw(8) << ss << left << setw(8) << jtr[i].number << setw(32) <<  jtr[i].Name << setw(16)  << jtr[i].Type1 << setw(8)
                     << jtr[i].HP << setw(8)  << jtr[i].Attack << setw(8)  << jtr[i].Defense << "\n" ;
                s = "";
                ss = "";
            }
            for( int i = 10; i < jtr.size()+1; i++ ){
                s = to_string(i);
                ss = "["+s+"]";
                cout << left<< setw(8) << ss << left << setw(8) << jtr[i-1].number << setw(32) <<  jtr[i-1].Name << setw(16)  << jtr[i-1].Type1 << setw(8)
                     << jtr[i-1].HP << setw(8)  << jtr[i-1].Attack << setw(8)  << jtr[i-1].Defense << "\n" ;
                s = "";
                ss = "";
            }
        }

        void buildtree(){
            int countsize = 1 ;
            bool haveadd = false ;
            int nowhigh = 1, hightest = 1 ; // initialize data

            TreeNode HPtree = new treenode;
            HPtree->jtt.push_back(jtr[0]); // store first data in tree
            HPtree->leftnext = NULL ;
            HPtree->rightnext = NULL ;
            TreeNode temp = HPtree;

            while( countsize < jtr.size() ){
                while( haveadd == false ){
                    if( temp->jtt[0].HP > jtr[countsize].HP ){ 
                        if( temp -> leftnext == NULL){ // create a left child node if the pointer left next is null
                            temp ->leftnext = new treenode;
                            temp = temp -> leftnext;
                            temp->leftnext = NULL ;
                            temp->rightnext = NULL ;
                            temp->jtt.push_back(jtr[countsize]);
                            haveadd = true;
                        }
                        else temp = temp -> leftnext;
                    }
                    else if ( temp->jtt[0].HP == jtr[countsize].HP ){ // push the same HP data
                        temp->jtt.push_back(jtr[countsize]);
                        haveadd = true;
                        nowhigh--;
                    }
                    else{ 
                        if( temp -> rightnext == NULL){ // create a right child node if the pointer rightnext is null
                            temp -> rightnext = new treenode;
                            temp = temp -> rightnext;
                            temp->leftnext = NULL ;
                            temp->rightnext = NULL ;
                            temp->jtt.push_back(jtr[countsize]);
                            haveadd = true;
                        }
                        else temp = temp -> rightnext;
                    }
                    nowhigh++;
                }
                if( nowhigh > hightest ) hightest = nowhigh; // if tree is higher then update the height
                temp = HPtree;
                nowhigh = 1;
                countsize++;
                haveadd = false;
            }

            cout << "HP tree height = " << hightest << endl;
            TreeNode find;
            cout << "Leftmost node:" << endl ;
            for( find = HPtree; find ->leftnext != NULL; find = find ->leftnext );
            printtree(find);
            cout << "Rightmost node:" << endl ;
            for( find = HPtree; find ->rightnext != NULL; find = find ->rightnext );
            printtree(find);
        }

        vector<jobType> GetFile(){
            return jtr;
        }
        TreeNode GetTree(){
            return HPtree;
        }
};

int main(){
    int command = 0;
    bool firsttime = true ;
    string fileName;
    string file_num = "" ;
    vector<jobType> jtr ;
    Tree tree;
    Heap heap;

    do {
        cout << endl << "***** Pokemon Tree and Heap *****";
        cout << endl << "* 0. QUIT                       *";
        cout << endl << "* 1. Read a file to build BST   *";
        cout << endl << "* 2. Transform it into Max Heap *";
        cout << endl << "*********************************";
        cout << endl << "Input a command(0, 1, 2):";
        cin >> command; // get the command
        if( command == 1 || command == 2) {
            if( command == 1 ){
                if(!jtr.empty()) jtr.clear(); // clearup
                cout << endl << "Input a file number [0: quit]:";
                fileName = "input";
                cin >> file_num ;
                int len = file_num.length();
                string s = "";
                for( int i = 0 ; i < len ; i++ ){
                    if( file_num[i] != '\t' && file_num[i] != ' ' )
                        s = s + file_num[i];
                }
                
                file_num = "";
                file_num = file_num + s;
                s = "";
                
                fileName = "input" + file_num + ".txt";
            }
            if( command == 1 ){
                if(tree.load(fileName)){
                    jtr = tree.GetFile();
                    tree.printvector();
                    tree.buildtree();
                }
                firsttime = false ;
            }
            else if ( command == 2 && firsttime == false ){
                heap.MaxHeapTransform(jtr);
            }
            else cout << "----- Execute Mission 1 first! -----" << endl ;
        }
        else if(command!=0) cout << "Command does not exist!" << endl ;

    } while( command != 0);
}