// 11127133 陳乙菁
# include <string>
# include <cstdlib>
# include <iostream>
# include <new>

#define MAX_LEN 255
using namespace std;

template <class T>
class expLIST {
    typedef struct qN {
        T value ;
        struct qN *next ;
    } listNode ;
    listNode *head, *tail ;
    listNode *temp ;

    public :
        expLIST(): head(NULL), tail(NULL){} 
        bool isEmpty() const {
            return head == NULL ;
        }

        void ins(const T inValue) { // 插入新的資料
            try {
                if( head == NULL ) { // 當list是空的時
                    head = new listNode();
                    head -> value = inValue ;
                    tail = head ;
                    tail -> next = NULL ;
                }
                else { // 當list不是空的
                    tail -> next = new listNode();
                    tail -> next -> value = inValue ;
                    tail = tail -> next ;
                    tail -> next = NULL ;
                }
            }
            catch(std::bad_alloc& ba) { 
                std::cerr << endl << "bad_alloc on stack caught:" << ba.what()<< endl ; 
            } 
        }

        void getHead(T& outValue) { // 取得第一個
            outValue = head -> value ;
        }

        void del(){ // 刪除
            if ( head != NULL ) {
                temp = head ;
                head = head -> next ;
                delete temp ;
                temp = NULL ;
            }
        }

        void del(T& outValue){ // 取得第一個之後刪掉
            getHead( outValue ) ;
            del() ;
        }

        int length(){ // 取得list的長度
            int i = 0 ;
            temp = head ;
            for( i = 0; temp != NULL; i++ ) {
                temp = temp -> next ;
            }
            return i ;
        }
        
        void print(){ //印出讀入內容
            for( temp = head; temp != NULL; temp = temp -> next ) 
                cout << temp -> value ;
        }

        void printpost(){ // 印出後序
            cout << "Postfix expression: " ;
            for( temp = head; temp -> next != NULL; temp = temp -> next ) 
                cout << temp -> value << ", " ;
            cout << temp -> value << endl ;
        }
        
        void clearUp(){
            for( int i = 0; i < length() && tail != NULL ; i++ ){
                for( temp = head; temp -> next != NULL; temp = temp -> next ) ;
            }
            tail = NULL ;
            head = NULL ;
            temp = NULL ;
        }
        
        ~expLIST(){
            clearUp();
        }
};

template <class T>
class expSTACK {
    typedef struct sN {
        T value ;
        struct sN *next ;
    } stackNode ;
    stackNode *topPtr = NULL, *temp = NULL, *head = NULL ;

    public :
        expSTACK(): topPtr(NULL){}
        bool isEmpty() const {
            return topPtr == NULL ; 
        }

        void push(const T inValue) { // 插入新的資料
            try {
                if( topPtr == NULL ) { // 當list是空的時
                    topPtr = new stackNode();
                    topPtr -> value = inValue ;
                    head = topPtr ;
                    topPtr -> next = NULL ;
                }
                else { // 當list不是空的時
                    topPtr -> next = new stackNode();
                    topPtr -> next -> value = inValue ;
                    topPtr = topPtr -> next ;
                    topPtr -> next = NULL ;
                }
            }
            catch(std::bad_alloc& ba) { 
                std::cerr << endl << "bad_alloc on stack caught:" << ba.what()<< endl ;
            }
        }

        void getTop( T& outValue ) { // 取得第一個
            if ( topPtr == NULL ) outValue = "" ;
            else outValue = topPtr -> value ;
        }

        void pop(){ // 移除第一個
            if ( head == topPtr ) {
                delete topPtr;
                topPtr = NULL;
            }
            else {
                for( temp = head; temp -> next != topPtr; temp = temp -> next ) ; // 讓指標指到第二個
                delete topPtr;
                topPtr = NULL;
                topPtr = temp;
            }
        } 

        void pop(T& outValue){ // 取得第一個之後刪掉
            getTop(outValue);
            pop();
        }

        int length(){ // 取得長度
            int i = 0 ;
            temp = head ;
            for( i = 0; temp != NULL; i++ ) {
                temp = temp -> next ;
            }
            return i ;
        }

        bool compare( string & tempe ){ // 比較是否有優先度更高的運算符號
            stackNode *sad ;
            string str ; // stack 裡面的
            int x = 0 ; // 即將存入的
            int y = 0 ; // stack 裡面的
            if ( tempe == "+" || tempe == "-" ) x = 0 ; 
            else x = 1 ;
            sad = topPtr ;
            for( int i = 0; i < length() && topPtr!= NULL ; i++ ){
                for( temp = head;  sad -> value != "(" && temp -> next != NULL; temp = temp -> next ) ;

                if ( sad -> value == "(" ) return false ;
                else if ( sad -> value == "+" || sad -> value == "-" || topPtr -> value == "(" ) y = 0 ;
                else y = 1 ;

                if ( y >= x ) { // 新存入的大於stack裡面的
                    tempe = sad -> value ;
                    return true ; 
                }
                sad = temp ;
            }
            
            return false ;
        }
        
        void clearUp(){ // 清空紀錄
            topPtr = NULL ;
            head = NULL ;
            temp = NULL ;
        }
        
        ~expSTACK(){ 
            while(!isEmpty())
                pop();
        }
};

bool isExp( string & str ){ // 另類防呆
    for (int i = 0; i < str.length(); i++ ) {
        if ( str[i] == '+' || str[i] == '-' || str[i] == '*' || str[i] == '/' 
            || str[i] == '(' || str[i] == ')' || ( str[i] <= '9' && str[i] >= '0' ) || str[i] == ' ' ) ;
        else {
            cout << "Error 1: " << str[i] << " is not a legitimate character." << endl ;
            return false ;
        }
    }
    return true ;
}

bool isBalanced(const string str ){ // 是否有不正確的括號
    int count = 0 ;
    for( int i = 0; i < str.length(); i++ ){
        if ( str[i] == '(' ) count++ ;
        else if ( str[i] == ')' ) count-- ; 
        if ( count < 0 ) {
            cout << "Error 2: there is one extra close parenthesis." << endl ;
            return false ;
        }
    }
    if ( count == 0 ) return true ;
    else if ( count > 0 ) { // 多一個左括號
        cout << "Error 2: there is one extra open parenthesis." << endl ;
        return false ;
    }
    else { // 多一個右括號
        cout << "Error 2: there is one extra close parenthesis." << endl ;
        return false ;
    }
}

bool isLegal( const string str ){
    if ( str.length() == 0 ) {
        cout << "Error 3: there is one extra operator." << endl ;
        return false ;
    }
    if( str[0] == '+' || str[0] == '-' || str[0] == '*' || str[0] == '/' ) { // 運算符號前面沒有東西有問題
        cout << "Error 3: there is one extra operator." << endl ;
        return false ;
    }
    else if ( str[0] == ')' && str[1] == '(' ) { // )(
        cout << "Error 2: there is one extra close parenthesis." << endl ;
        return false ;
    }
    else if ( str[str.length()-1] == '+' || str[str.length()-1] == '-' || str[str.length()-1] == '*' || str[str.length()-1] == '/' ) {
        cout << "Error 3: there is one extra operator." << endl ;
        return false ;
    }
    for( int i = 1; i < str.length(); i++ ) {
        if( str[i-1] == ')' && ( str[i] <= '9' && str[i]>= '0' ) ) { // 數字前一個是右括號有問題
            cout << "Error 3: there is one extra operand." << endl ;
            return false ; 
        }
        else if ( str[i-1] == ')' && str[i] == '(' ) { // )(
            cout << "Error 3: there is one extra operand." << endl ;
            return false ;
        }
        else if ( ( str[i] == '+' || str[i] == '-' || str[i] == '*' || str[i] == '/' ) // 運算符號前一個是運算符號有問題
                   && ( str[i-1] == '+' || str[i-1] == '-' || str[i-1] == '*' || str[i-1] == '/' ) ) {
            cout << "Error 3: there is one extra operator." << endl ;
            return false ; 
        }
        else if ( ( str[i-1] <= '9' && str[i-1]>= '0' ) && str[i] == '(' ) { // 左括號前面是數字有問題
            cout << "Error 3: there is one extra operand." << endl ;
            return false ;
        }
        else if ( str[i-1] == '(' && str[i] == ')' ) { // ()有問題
            cout << "Error 3: it is not infix in the parentheses." << endl ;
            return false ; 
        }
        else if ( ( str[i] == '+' || str[i] == '-' || str[i] == '*' || str[i] == '/' ) // 運算符號前一個是左括號有問題
                   && ( str[i-1] == '(' ) ) {
            cout << "Error 3: it is not infix in the parentheses." << endl ;
            return false ; 
        }
        else if ( ( str[i-1] == '+' || str[i-1] == '-' || str[i-1] == '*' || str[i-1] == '/' ) // 運算符號後一個是右括號有問題
                   && ( str[i] == ')' ) ) {
            cout << "Error 3: it is not infix in the parentheses." << endl ;
            return false ;
        }
    }
    return true ;
}

expLIST<string> str2list( const string str ){
    expLIST<string> list ;
    string temp, tem ;
    for(int i = 0; i < str.length(); i++ ) {
        if ( str[i] == ' ' ) continue ; // 空字元
        else if ( str[i] <= '9' && str[i] >= '0' ) temp.push_back(str[i]) ; // 數字
        else { // 運算符號
            if ( temp != "" ){
               list.ins(temp) ;
               temp = "" ;
            }
            tem = str[i] ;
            list.ins(tem) ;
        }
    }
    if ( temp != "" ){
        list.ins(temp) ;
        temp = "" ;
    }

    return list ;
}

bool isnum( string str ){ // 判斷是不是數字
    for( int i = 0; i < str.length(); i++ ){
        if ( str[i] > '9' || str[i] < '0' ) return false ;
    }
    return true ;
}

bool infix2postfix( expLIST<string> prelist){
    expLIST<string> list ;
    expSTACK<string> stack ;

    string temp, tem ;
    bool judge = false ;
    int len = prelist.length() ;
    for( int i = 0; i < len ; i++ ){
        prelist.del(temp) ; // 取出頭並刪掉
        if ( isnum(temp) ) // 是數字
            list.ins(temp) ;
        else{ // 是符號
            if ( temp != ")" ) { // 非右括號
                if ( temp == "(" ) stack.push(temp) ; // 是左括號
                else { // +-*/
                    tem = temp ;
                    while( stack.compare( temp ) ) { // stack較大
                        list.ins(temp) ;
                        stack.pop() ;
                        temp = tem ;
                    }
                    stack.push(tem) ;
                }
            }
            else if ( temp == ")" ) { // 是右括號
                stack.getTop(temp) ; // 拿出
                while( temp != "(" ){
                    stack.pop() ; // 刪掉
                    list.ins(temp) ;
                    stack.getTop(temp) ;
                }
            }
        }
    }
    
    stack.getTop(temp) ; // 把stack裡所有自元印出
    while( temp != "" ) {
        if ( temp != "(" )
            list.ins(temp) ;
        stack.pop() ;
        stack.getTop(temp) ;
    }
    
    list.printpost(); // 印出後序
    prelist.clearUp(); // 清空之前紀錄
    stack.clearUp(); // 清空之前紀錄
    return true ;
}

string deletespace( string infixS ){ // 刪除空格
    string correct = "";
    for ( int i = 0; i < infixS.length(); i++ ){
        if ( infixS[i] != ' ' ) correct = correct + infixS[i] ;
    }
    return correct ;
}

int main(void){
    int command = 0;
    expLIST<string> list ;
    do{
        string infixS;

        cout << endl << "*Arithmatic Expression Evaluator*";
        cout << endl << "*0.QUIT                         *";
        cout << endl << "*1.Infix2postfix Transformation *";
        cout << endl << "******************************";
        cout << endl << "Input a choice(0,1):";
        cin >> command;
        cin.ignore(MAX_LEN,'\n');
        switch(command){
            case 0:break;
            case 1: cout << endl << "Input an infix expression:"; // 轉成後序
                    getline(cin, infixS);
                    infixS = deletespace( infixS ) ;
                    if ( isExp(infixS) && isBalanced(infixS) && isLegal(infixS) ){
                        list = str2list(infixS);
                        cout << "It is a legitimate infix expression." << endl ;
                        if(infix2postfix( list ));
                    }
                    break;
            default: cout << endl << "Command does not exist!" << endl ;
            list.clearUp();
            infixS = "" ;
        }
    } while ( command != 0 ) ;
    system("pause");

    return 0;
}