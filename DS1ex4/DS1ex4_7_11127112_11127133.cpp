// 11127112 莊沛儒 11127133 陳乙菁
# include <iostream>
# include <fstream>
# include <string>
# include <vector>
# include <cstdlib>
# include <iomanip>
# include <string.h>
# include <sstream>
using namespace std;

int count = 1 ;
bool have = false ;

struct node {
    string schoolname;
    string departmentname;
    string typeofclass;
    string leveltype;
    int studentnum;
    int teachernum;
    int graduatednum;
    node *next;
}; // store input data

struct treenode {
    string schoolname;
    string departmentname;
    string typeofclass;
    string leveltype;
    int studentnum;
    int teachernum;
    int graduatednum;
    int key;
    treenode *leftnext;
    treenode *rightnext;
}; // store tree
typedef struct jT{
    int OID;
} jobType ; // vector structure

typedef node* Node;
typedef treenode* TreeNode;

template <class T>
class  expSTACK
{
    typedef struct sN {         // structure of each element in stack
        T              value;
        struct sN     *next;       // next element
    }  stackNode;
    stackNode *topPtr;         // only one data member

public:

    expSTACK()     // constructor with initialization
    {
        topPtr = NULL;
    } // end expSTACK initializer

    bool isEmpty() {        // decide whether stack is empty
        if( topPtr == NULL )return true;
        else return false;
    }  // end expSTACK::isEmpty()

    void push( const T inValue) { // add one element into stack
        try {
          if ( topPtr == NULL ){
            topPtr = new stackNode;
            topPtr-> value = inValue;
            topPtr -> next = NULL;
          }
          else{
            stackNode *temp = new stackNode;
            temp -> value = inValue;
            temp -> next = topPtr;
            topPtr = temp;
          }
        }
        catch (std::bad_alloc&ba){  // unable to allocate space
            std::cerr<< endl << "bad_alloc on stack caught:" << ba.what() << endl;
        } // end catch
    }  // end expSTACK::push

    void getTop( T & outvalue){  // get the top of stack without removal
        if(!isEmpty())outvalue = topPtr -> value;
    }  // end expSTACK::getTop

    void pop() {                 // remove the top of stack
        if(!isEmpty()){
            stackNode *temp = topPtr;
            topPtr = topPtr -> next;
            temp -> next = NULL;
            delete temp;
            temp = NULL;
        }
    } // end expSTACK::pop without output parameter

    void pop( T & outValue){     // get the top of stack and remove it
        if(!isEmpty()){
            outValue = topPtr -> value;
            stackNode *temp = topPtr;
            topPtr = topPtr -> next;
            temp -> next = NULL;
            delete temp;
            temp = NULL;
        }
    } // end expSTACK::pop with output parameter

    ~expSTACK(){
        while(!isEmpty())
            pop();
    } // end destructor

}; // end expSTACK class

class Treenum{ // number of graduate tree
public:
void searchgraduatenumtree(TreeNode rootofgraduate, int num){

    TreeNode temp = rootofgraduate ;
    expSTACK<TreeNode> stack ;
    int i = 1 ;

    cout << "Search results: " << endl ;
    while( !stack.isEmpty() || temp != NULL ){
        while(temp != NULL) {
            if ( temp -> graduatednum >= num ) { // print out first
                cout << "[" << i << "]   " << temp ->schoolname << "\t"
                     <<  temp -> departmentname << "\t"
                     << temp -> typeofclass << "\t"
                     << temp -> leveltype << "\t"
                     << temp -> studentnum << "\t"
                     << temp -> teachernum << "\t"
                     << temp -> graduatednum << "\n";
                i++ ;
            }
            stack.push(temp->rightnext); // push right node
            if( temp -> graduatednum > num ){ // go to the left node
                temp = temp-> leftnext ;
            }
            else temp = NULL ;
        }
        stack.pop(temp); // go to the right node
    }
    if (i == 1) cout << "There is no match!" << endl ;
}

    void sent(TreeNode & A, TreeNode & B){
        A ->schoolname  = B -> schoolname;
        A ->departmentname = B -> departmentname;
        A ->typeofclass = B -> typeofclass;
        A ->leveltype = B -> leveltype;
        A ->studentnum = B ->  studentnum;
        A ->teachernum = B -> teachernum;
        A ->graduatednum = B -> graduatednum;
    }

TreeNode getmin(TreeNode root) {
  TreeNode curr = root;

  while (curr != NULL && curr->leftnext != NULL ) {
    curr = curr->leftnext;
  }
  return curr ;
}

TreeNode deleteNode(TreeNode & temp, int num, string name ) {

  if (temp == NULL) return NULL;

  if (num < temp->graduatednum ) temp->leftnext = deleteNode(temp->leftnext, num,name);
  else if ( num > temp->graduatednum ) temp->rightnext = deleteNode(temp->rightnext, num,name);
  else{ // have the same name
    if(num == temp->graduatednum && name.compare( temp ->schoolname ) == 0){
        cout << "["<< count << "]" << temp ->schoolname << "\t"
             <<  temp -> departmentname << "\t"
             << temp -> typeofclass << "\t"
             << temp -> leveltype << "\t"
             << temp -> studentnum << "\t"
             << temp -> teachernum << "\t"
             << temp -> graduatednum << "\n";
            count ++ ;
        if(temp->leftnext == NULL&&temp->rightnext == NULL){
            delete temp;
            temp = NULL ;
            return NULL ;
        }
        if (temp->leftnext == NULL) { // don't have leftchild or don't have both
          TreeNode tt = temp->rightnext;
          delete temp;
          temp = NULL ;
          return tt ;
        } 
        else if (temp->rightnext == NULL) { // don't have rightchild
          TreeNode tt = temp->leftnext;
          delete temp;
          temp = NULL ;
          return tt ;
        }
        else{// have bothside child
           TreeNode Parent = temp ;
           TreeNode down = temp->rightnext ;
           while(down->leftnext!=NULL){
            Parent = down ;
            down = down ->leftnext ;
           }
           if(Parent != temp) Parent->leftnext = down ->rightnext ;
           else Parent->rightnext = down->rightnext;
           sent(temp,down);
           delete down ;
           return temp ;
        }   
    }
    else temp->rightnext = deleteNode(temp->rightnext, num,name);
  }
  
  return temp;
}

};

class Treeschoolname{ // school name tree
public:

    void searchschoolnametree(TreeNode rootofname, string name){
        TreeNode temp = rootofname ;
        expSTACK<TreeNode> stack ;
        int i = 1 ;

        cout << "Search results: " << endl ;
        while( !stack.isEmpty() || temp != NULL ){
            while(temp != NULL) {
                if ( temp ->schoolname == name ) { // print out first
                    cout << "[" << i << "]   " << temp ->schoolname << "\t"
                         <<  temp -> departmentname << "\t"
                         << temp -> typeofclass << "\t"
                         << temp -> leveltype << "\t"
                         << temp -> studentnum << "\t"
                         << temp -> teachernum << "\t"
                         << temp -> graduatednum << "\n";
                    i++ ;
                }
                stack.push(temp->rightnext); // push right node
                if( temp ->schoolname > name ){ // go to the left node
                    temp = temp-> leftnext ;
                }
                else temp = NULL ;
            }
            stack.pop(temp); // go to the right node
        }
        if (i == 1) cout << "There is no match!" << endl ;
    }

TreeNode getmin(TreeNode root) {
  TreeNode curr = root;
  while (curr != NULL && curr->leftnext != NULL ) {
    curr = curr->leftnext;
  }
  return curr;
}

    void sent(TreeNode & A, TreeNode & B){
        A ->schoolname  = B -> schoolname;
        A ->departmentname = B -> departmentname;
        A ->typeofclass = B -> typeofclass;
        A ->leveltype = B -> leveltype;
        A ->studentnum = B ->  studentnum;
        A ->teachernum = B -> teachernum;
        A ->graduatednum = B -> graduatednum;
    }

TreeNode deleteNode(TreeNode temp, string num) {

  if (temp == NULL) return NULL;

  if (num < temp->schoolname )temp->leftnext = deleteNode(temp->leftnext, num);
  else if (num > temp->schoolname)temp->rightnext = deleteNode(temp->rightnext, num);
  else { // have the same name
  have = true ;
    if (temp->leftnext == NULL) { // don't have leftchild or don't have both
      TreeNode tt = temp->rightnext;
      delete temp;
      temp = NULL ;
      temp = deleteNode(tt, num);
    }
    else if (temp->rightnext == NULL) { // don't have rightchild
      TreeNode tt = temp->leftnext;
      delete temp;
      temp = NULL ;
      temp = deleteNode(tt, num);
    }
    else { // have bothside child
        TreeNode tt = getmin(temp->rightnext);
        sent(temp,tt);
        if(temp ->rightnext == tt) temp ->rightnext = tt ->rightnext ;
        delete tt;
        tt = NULL ;
        temp = deleteNode(temp, num);
    }
  }
  return temp;
}

};

class Tree{
private:
    Node file = NULL;
    TreeNode rootofgraduate = NULL,rootofname = NULL;
    
    void showJob( Node & temp ){
        cout << temp ->schoolname << "\t"
             <<  temp -> departmentname << "\t"
             << temp -> typeofclass << "\t"
             << temp -> leveltype << "\t"
             << temp -> studentnum << "\t"
             << temp -> teachernum << "\t"
             << temp -> graduatednum << "\n";
    }
    void deletenode( TreeNode node){ // delete every node in tree
        if( !node ){
            return;
        }

        deletenode( node -> leftnext);
        deletenode( node -> rightnext);
        delete(node);
    }
public:
    Tree(){  // constructor
       file = NULL;
       TreeNode rootofgraduate = NULL;
       TreeNode rootofname = NULL;
    }
    ~Tree(){  // destructor
        if(file!=NULL){
            Node temp = file;
            while(file != NULL){
                file = file -> next;
                delete temp;
                temp = file;
            }
        }
        if(rootofgraduate != NULL ){  // delete hole graduate tree
            deletenode(rootofgraduate);
            delete rootofgraduate;
        }
        if(rootofname != NULL ){  // delete hole name tree
            deletenode(rootofname);
            delete rootofname;
        }
    }
    int HeightofTree(TreeNode temp){ // calculate the height of tree
        if(temp == NULL){
            return 0;
        }
        else{
            int leftheight = HeightofTree(temp -> leftnext); // calculate the height of left subtree
            int rightheight =  HeightofTree( temp -> rightnext ); // calculate the height of right subtree

            if( leftheight >= rightheight ){ // if left subtree is higher than right subtree or equal to subtree
                return leftheight+1;
            }
            else{// if right subtree is higher than left subtree
                return rightheight+1;
            }
        }
    } // HeightofTree()

    void Deletepoint( string s, int & graduatenum){ //printout delete point
      Node temp = file;
      int i = 1;
      
      vector<jobType> jtr ;
      while( temp!= NULL ){
        if( s.compare(temp->schoolname) == 0 ){ //find the same schoolname
            graduatenum = temp ->graduatednum ;
            cout << "[" << i << "]";
            i++;
            showJob(temp);
        }
        temp = temp -> next;
      }

    }
    bool load(string filename){  // load the file from input.txt
            file = NULL ; // node head of file
            Node temp1;
            int num = 1;  // use to store the value transfer from sting which was read in
            bool isfinish = false;
            string temp;  // reading a sting
            string s;
            int num1 = 1; // the total number of all data
            fstream inputdata;
            inputdata.open(filename); // open a txt.

            if( inputdata.is_open()){  // if open the file is success

                for( int i = 0 ; i < 2 ; i++ ){
                    getline(inputdata,temp);
                }

                getline(inputdata,temp);
                while(!inputdata.eof()) {  // while didn't reach the end of file
                    getline(inputdata,temp);
                    if(!inputdata.fail()){  // if inputdata has thing
                        if( file == NULL ){  // if file node is null
                            file = new node;  // create head node
                            file -> next = NULL;
                            temp1 = file;
                        }
                        else{  // create a node
                            temp1 -> next = new node;
                            temp1 = temp1 -> next ;
                            temp1 -> next = NULL;
                        }
                        int len = temp.length();
                        int t = 0;
                        for( int i = 1 ; i <= 12 ; i++ ){
                          string ss = "";
                          while( temp[t]!= '\t' && t <= len ){
                           ss = ss + temp[t];
                            t = t + 1;
                          }
                          t+=1;

                          if( i == 2){
                            temp1 ->schoolname = ss;
                          }
                          else if ( i == 4 ){
                            temp1 ->departmentname = ss;
                          }
                          else if ( i == 5 ){
                            temp1 ->typeofclass = ss;
                          }
                          else if ( i == 6 ){
                            if( ss.compare("\0") != 0 ){
                                temp1 ->leveltype = ss;
                            }
                          }
                          else if ( i == 7 ){
                                int l = ss.length();
                                for( int i = 0 ; i < l ; i++ )
                                {
                                    if( (int) ss[i] >= 48 && (int)ss[i] <= 57 ){
                                        s = s + ss[i];
                                    }
                                }
                                num = stoi(s);
                                temp1 ->studentnum = num;
                          }
                          else if ( i == 8){
                                int l = ss.length();
                                for( int i = 0 ; i < l ; i++ )
                                {
                                    if( (int) ss[i] >= 48 && (int)ss[i] <= 57 ){
                                        s = s + ss[i];
                                    }
                                }
                                num = stoi(s);
                                temp1 ->teachernum = num;
                          }
                          else if( i == 9 ){
                              int l = ss.length();
                                for( int i = 0 ; i < l ; i++ )
                                {
                                    if( (int) ss[i] >= 48 && (int)ss[i] <= 57 ){
                                        s = s + ss[i];
                                    }
                                }
                              num = stoi(s);
                              temp1 ->graduatednum = num;
                          }

                          s = "";

                        }
                        num1++;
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

        void store( TreeNode & rootofgraduate ,Node & temp) {
            rootofgraduate ->schoolname  = temp ->schoolname;
            rootofgraduate ->departmentname = temp ->departmentname;
            rootofgraduate ->typeofclass = temp ->typeofclass;
            rootofgraduate ->leveltype = temp ->leveltype;
            rootofgraduate ->studentnum = temp -> studentnum;
            rootofgraduate ->teachernum = temp ->teachernum;
            rootofgraduate ->graduatednum = temp ->graduatednum;
            rootofgraduate ->leftnext = NULL;
            rootofgraduate -> rightnext = NULL;
        }

        void BuildGraduateTree( Node & file, TreeNode & rootofgraduate ){  // build a tree the key is graduated student num
            Node temp = file;
            bool haveadd = false; // if is added the information into the tree
            int hight = 0, high = 0; // calculate the hight of a tree
            rootofgraduate = new treenode;  // creat the root of a tree
            store(rootofgraduate, temp);
            high = 1;
            TreeNode temp1 = rootofgraduate; // temp point to root
            temp = temp -> next; // pointer point to file
            while(temp != NULL ){ // while the data still have
                while( haveadd != true ){ // while the information hasn't add
                    if( temp1 -> graduatednum > temp -> graduatednum){ // leftsubtree // if the tree graduaenum value is bigger than file value
                        if( temp1 -> leftnext == NULL){  // create a left child node if the pointer left next is null
                            temp1 ->leftnext = new treenode;
                            temp1 = temp1 -> leftnext;
                            store(temp1, temp);
                            high = high + 1;  // high num plus1
                            haveadd = true;
                        }
                        else
                        {
                            temp1 = temp1 -> leftnext; // point to the next left node
                            high = high+1;  // high num of tree +1
                        }
                    }
                    else{ // rightsubtree;
                        if(temp1 -> rightnext == NULL){ // create a right child node if the pointer right next is null
                            temp1 -> rightnext = new treenode;// create a left child node if the pointer left next is null
                            temp1 = temp1 -> rightnext;
                            store(temp1, temp);
                            haveadd = true;
                            high = high + 1;
                        }
                        else{
                                temp1 = temp1 -> rightnext;
                                high = high + 1;
                        }
                    }
                }
                if( high > hight ) hight = high; // if the high of tree counted is higher than the current highest tree, replace the high
                temp1 = rootofgraduate;
                high = 1;
                temp = temp -> next; // next data
                haveadd = false;
            }

            cout << "Tree height {Number of graduates} = " << hight << endl;
        }

        void BuildNameTree( Node & file, TreeNode & rootofname ){// build a tree the key is school name
            Node temp = file;
            bool haveadd = false;
            int hight = 0, high = 0;
            int i = 1 ;
            rootofname = new treenode;
            store(rootofname, temp);
            high = 1;
            TreeNode temp1 = rootofname; // pointer point to root
            temp = temp -> next; // pointer point to file
            i++ ;
            while(temp != NULL ){ // while file list still have data
                while( haveadd != true ){ // if the data is add
                    if( temp1 -> schoolname > temp -> schoolname){ // leftsubtree // if the tree name value is bigger than file value
                        if( temp1 -> leftnext == NULL){// create a left child node if the pointer left next is null
                            temp1 ->leftnext = new treenode;
                            temp1 = temp1 -> leftnext;
                            store(temp1, temp);
                            high = high + 1;
                            haveadd = true;
                        }
                        else
                        {
                            temp1 = temp1 -> leftnext;
                            high = high+1;
                        }
                    }
                    else{ // rightsubtree;
                        if(temp1 -> rightnext == NULL){
                            temp1 -> rightnext = new treenode;
                            temp1 = temp1 -> rightnext;
                            store(temp1, temp);
                            haveadd = true;
                            high = high + 1;
                        }
                        else{
                                temp1 = temp1 -> rightnext;
                                high = high + 1;
                        }
                    }
                }
                if( high > hight ) hight = high;
                temp1 = rootofname;
                high = 1;
                temp = temp -> next;
                haveadd = false;
            }
            cout << "Tree height {School name} = " << hight << endl;
        }

        Node GetFile(){
            return file;
        }
};

int main(){
    Tree tree;
    Treenum treenum ;
    Treeschoolname treeschoolname ;
    Node file = NULL;
    TreeNode rootofgraduate = NULL, rootofname = NULL; // root of graduate tree
    int command = 0;
    string fileName = "input";
    string num;
    bool firsttime = true;
    vector<jT>  jt;
    do {
        cout << endl << "*** University Graduate Information Ssystem***";
        cout << endl << "*0. Quit                                      *";
        cout << endl << "*1. Create Two binary Search Trees            *";
        cout << endl << "*2. Search by Number of Graduates             *";
        cout << endl << "*3. Search by school Name                     *";
        cout << endl << "***********************************************";
        cout << endl << "Input a command(0, 1-4):";
        cin >> command; // get the command
        cin.ignore(256,'\n');
        if( command == 1 || command == 2 || command == 3 || command == 4 ) {
            if( command == 1 ){
                num = "" ;
                firsttime = true;
                rootofgraduate = NULL, rootofname = NULL;
                file = NULL;

                fileName = "input";
                cout << endl << "Input a file number: ";
                getline(cin,num);
                int len = num.length();
                string s = "";
                for( int i = 0 ; i < len ; i++ ){
                    if( num[i] != '\t' && num[i] != ' ' )
                        s = s + num[i];
                }
                num = "";
                num = num + s;
                s = "";
                // cout<<endl;
                fileName = fileName + num + ".txt";
            }
            if( command == 1 ){
                file == NULL ;
                if(tree.load(fileName)){
                    file = tree.GetFile();
                    tree.BuildNameTree(file,rootofname);
                    tree.BuildGraduateTree(file,rootofgraduate);
                }
                firsttime = false ;
            }
            else if( command == 2 && firsttime == false ){
                cout << endl << "Input a number of graduate:" ;
                getline(cin,num);
                int len = num.length();
                string s = "";
                for( int i = 0 ; i < len ; i++ ){ // Fool-proof mechanism
                    if( num[i] != '\t' && num[i] != ' ' ){
                        s = s + num[i];
                    }
                }
                num = "";
                num = num + s;
                s = "";
                cout << endl;

                int number = stoi(num) ;
                treenum.searchgraduatenumtree(rootofgraduate, number); // traversal
            }
            else if( command == 3 && firsttime == false ){
                cout << endl << "Input a school name:" ;
                getline(cin,num);
                int len = num.length();
                string s = "";
                for( int i = 0 ; i < len ; i++ ){ // Fool-proof mechanism
                    if( num[i] != '\t' && num[i] != ' ' ){
                        s = s + num[i];
                    }
                }
                num = "";
                num = num + s;
                s = "";
                cout << endl;

                treeschoolname.searchschoolnametree(rootofname, num); // traversal
            }
            else if( command == 4 && firsttime == false ){
                cout << endl << "Input a school name:" ;
                getline(cin,num);
                int len = num.length();
                string s = "";
                for( int i = 0 ; i < len ; i++ ){ // Fool-proof mechanism
                    if( num[i] != '\t' && num[i] != ' ' ){
                        s = s + num[i];
                    }
                }
                num = "";
                num = num + s;
                s = "";
                cout << endl;

                Node tp = file;
                while( tp!= NULL ){ //find same name in treeschoolname tree
                    if( num.compare(tp->schoolname) == 0 ){
                        rootofname = treeschoolname.deleteNode(rootofname, num);
                    }
                    tp = tp -> next ;
                }

                if( have == true) cout << "Deleted records:" << endl ;
                else cout << "There is no match!" << endl ;

                have = false ;

                tp = file;
                while( tp!= NULL ){ //find same name in rootofgraduate tree
                    if( num.compare(tp->schoolname) == 0 ){
                        rootofgraduate = treenum.deleteNode(rootofgraduate, tp ->graduatednum, num);
                    }
                    tp = tp -> next ;
                }
                count = 1 ;
                cout << "Tree Height {School Name} = " << tree.HeightofTree(rootofname) << endl ;
                cout << "Tree Height {School Graduate} = " << tree.HeightofTree(rootofgraduate) << endl ;

            }
            
            else cout << "Please choose command 1 first!" << endl ;
        }
        else if(command!=0) cout << "Command does not exist!" << endl ;

    } while( command != 0);
}