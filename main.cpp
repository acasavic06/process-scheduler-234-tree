#include <complex>
#include <cstring>
#include <iostream>
#include <fstream>
#include <queue>
#include <deque>
#include <stack>
#include <string>
#include <windows.h>
#include <cstdlib>
#include <ctime>

#define RED 12
#define WHITE 7

void setColor(int color) {
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), color);
}

using namespace std;

class Info {
public:
    Info(string name="", int timeToComplete=0, int maximumWaitingTime=0)
    : name(name),
    timeToComplete(timeToComplete),
    maximumWaitingTime(maximumWaitingTime),
    currentWaitingTime(0),
    executionTime(0){
    }
    string getName() {
        return name;
    }

    int getTimeToComplete() {
        return timeToComplete;
    }

    int getMaximumWaitingTime() {
        return maximumWaitingTime;
    }

    int getCurrentWaitingTime(){
        return currentWaitingTime;
    }

    int getExecutionTime() {
        return executionTime;
    }

    void setExecutionTime(int time) {
        executionTime = time;
    }

    void setCurrentWaitingTime(int time) {
        currentWaitingTime = time;
    }

    void printInfo(int boja) {
        if (boja==0)setColor(RED);
        cout <<  name << " " << timeToComplete << " " <<  maximumWaitingTime << " " << executionTime << " " << currentWaitingTime;
        setColor(WHITE);
    }


    bool compare(Info* el) {
        if (!el) return false;
        return (name == el->getName()) &&
               (timeToComplete == el->getTimeToComplete()) &&
               (maximumWaitingTime == el->getMaximumWaitingTime());
    }

private:
    string name;
    int timeToComplete;
    int maximumWaitingTime;
    int currentWaitingTime;
    int executionTime;
};

class Node{
public:
    Node(Info* el=nullptr,Node *pret=nullptr, Node* pointer0=nullptr,Node* pointer1=nullptr) {
        setPointer(0,pointer0);
        setPointer(1,pointer1);

        for (int i = 2; i < 5; i++) {
            pointers[i] = nullptr;
        }
        setPret(pret);
        info[0]=nullptr;
        info[1]=el;
        info[2]=nullptr;
    }
    ~Node() {
        /*for (int i = 0; i < 3; i++) {
            delete info[i];
            info[i]=nullptr;
        }*/
    }

    Node* getPointer(int const i) {
        return pointers[i];
    }
    Node* getPret() {
        return pret;
    }
    int getTime(int const i) {
        return info[i]->getCurrentWaitingTime();
    }
    Info* getInfo(int const i) {
        return info[i];
    }
    void setPointer(int const i,Node* el) {
        pointers[i]=el;
    }
    void setPret(Node* el) {
        pret = el;
    }
    void setInfo(int const i,Info* el) {
        info[i]=el;
    }

    void dodaj(queue <Node*>& q, vector <Info*>& niz, int time) {
        for (int i = 0; i < 3; i++) {
            if (getInfo(i)) {
                int newTime=(getInfo(i)->getCurrentWaitingTime()+time)%(getInfo(i)->getMaximumWaitingTime());
                if (getInfo(i)->getCurrentWaitingTime() + time >= getInfo(i)->getMaximumWaitingTime()) {
                    niz.push_back(getInfo(i));
                }else {
                    getInfo(i)->setCurrentWaitingTime(newTime);
                }
            }
        }
        for (int i = 0; i < 4; i++) {
            if (getPointer(i)) {
                q.push(getPointer(i));
            }
        }
    }

    int findFirstInfo() {
        for (int i=0;i<3;i++) {
            if (getInfo(i)) {
                return i;
            }
        }
        return -1;
    }

    int findDeleteInfo(Node* node) {
        if (keyCount()==3) {
            return findIndex(node);
        }
        if (keyCount()==2) {
            if (getInfo(2)) {
                return findIndex(node)+1;
            }
            return findIndex(node);
        }

        return findIndex(node)+1;
    }

    void printNode() {
        cout << " $$ ";
        for (int i=0; i<3; i++) {
            if (info[i] && info[i]->getName().length() > 0) {
                if (i==0 || i==2) {
                    info[i]->printInfo(0);
                }else {
                    info[i]->printInfo(1);
                }
                if (i!=2 && info[i+1] && info[i+1]->getName().length() > 0) {
                    cout << ", ";
                }
            } else {
                cout << "[empty] ";
            }
        }
        cout << endl;
    }

    int findIndex(Node* node ) {
        for (int i=0;i<=4;i++) {
            if (pointers[i] && node==pointers[i]) {
                return i;
            }
        }
        return -1;
    }

    int findInfo(Info* el) {
        for (int i=0;i<=2;i++) {
            if (info[i] && info[i]->compare(el)) {
                return i;
            }
        }
        return -1;
    }

    Node* findSledbenik(Info* el) {
        int index=findInfo(el);
        Node* rightChild = nullptr;
        if (index == 0) {
            rightChild = getPointer(1);
        }
        else if (index == 1) {
            if (getInfo(0)) rightChild = getPointer(2);
            else rightChild = getPointer(1);
        }
        else if (index == 2) {
            if (getInfo(0)) rightChild = getPointer(3);
            else rightChild = getPointer(2);
        }

        Node* successorNode = rightChild;
        while (successorNode && !successorNode->isLeaf()) {
            successorNode = successorNode->getPointer(0);
        }
        return successorNode;
    }

    Node* findRealBrother() {
        Node* prethodnik=getPret();
        int i=prethodnik->findIndex(this);
        if (i>0)return prethodnik->getPointer(i-1);
        return nullptr;
    }

    Node* findFakeBrother() {
        Node* prethodnik=getPret();
        int i=prethodnik->findIndex(this);
        if (i<3)return prethodnik->getPointer(i+1);
        return nullptr;
    }

    /*Node* findRealBrother() {
        if (getPret()==nullptr) return nullptr;
        Node* prethodnik=getPret();
        int i=prethodnik->findIndex(this);
        int k=prethodnik->keyCount();
        if (k==1) {
            if (i==0)return prethodnik->getPointer(1);
            return prethodnik->getPointer(0);
        }
        if (k==2) {
            if (i == 0) return prethodnik->getPointer(1);
            if (i == 1) return prethodnik->getPointer(0);
            if (i == 2) return prethodnik->getPointer(1);
        }
        if (k==3) {
            if (i==0) return prethodnik->getPointer(1);
            if (i==1) return prethodnik->getPointer(0);
            if (i==2) return prethodnik->getPointer(3);
            if (i==3) return prethodnik->getPointer(2);
        }
        return nullptr;
    }*/

    void deleteNode(int index) {
        if (index == 0 || index == 2) {
            setInfo(index,nullptr);
        }
        else {
            if (getInfo(0)) {
                setInfo(1,getInfo(0));
                setInfo(0,nullptr);
            }else {
                setInfo(1,getInfo(2));
                setInfo(2,nullptr);
            }
        }
    }



    int keyCount();
    bool isFull();
    bool isOneKey();
    bool isLeaf();
    bool isEmpty();
    bool less(Info* a, Info* b);
    bool equal(Info* a, Info* b);
    void addInfo(Info* el);
    void deleteLeaf();

    /*Node* addIntoFullNode(Info* el,int slucaj=0);
    */
    Node* addIntoFullNode(Info* el);
    void setPointers(int const index,Node* a,Node* b) {
        for (int i=3;i>index;i--) {
            setPointer(i+1,getPointer(i));
        }
        setPointer(index,a);
        setPointer(index+1,b);
    }

    Node* findLastFullParent() {
        Node* parent=this;
        Node* parentparent=getPret();
        while (parentparent!=nullptr && parentparent->isFull()) {
            parent=parentparent;
            parentparent=parentparent->getPret();
        }
        return parent;
    }

    Node* findNextNode(Info* el) {
        if (less(el,getInfo(0)))
            return getPointer(0);
        if (less(el, getInfo(1)))
            return getPointer(1);
        if (less(el, getInfo(2)))
            return getPointer(2);
        return getPointer(3);
    }

    void split() {
        Node* pret=getPret();
        Info* blackKey=getInfo(1);
        Node* left = new Node(getInfo(0), pret,getPointer(0),getPointer(1));
        Node* right = new Node(getInfo(2), pret,getPointer(2),getPointer(3));

        for (int i = 0; i < 2; i++) {
            if (left->getPointer(i))  left->getPointer(i)->setPret(left);
            if (right->getPointer(i)) right->getPointer(i)->setPret(right);
        }

        int index = pret->findIndex(this);
        for (int i=pret->keyCount();i>index;i--) {
            pret->setPointer(i+1,pret->getPointer(i));
        }
        pret->setPointer(index,left);
        pret->setPointer(index+1,right);

        pret->addInfo(blackKey);
    }

private:
    Node* pret;
    Info* info[3];
    Node* pointers[5]; //za slucaj kada dodajemo u pun list gde je pun i roditelj
};

int Node::keyCount() {
    int i=0;
    for (int j=0; j<3; j++) {
        if (info[j]!=nullptr)i++;
    }
    return i;
}
bool Node::isFull() {
    if (keyCount()==3) return true;
    return false;
}
bool Node::isOneKey() {
    if (keyCount()==1)return true;
    return false;
}
bool Node::isEmpty() {
    if (keyCount()==0) return true;
    return false;
}
bool Node::isLeaf() {
    for (int i=0; i<4;i++) {
        if (pointers[i]!=nullptr)return false;
    }
    return true;
}

/*bool Node::less(Info* a, Info* b) {
    if (a->getCurrentWaitingTime() != b->getCurrentWaitingTime())
        return a->getCurrentWaitingTime() < b->getCurrentWaitingTime();
    return a->getName() < b->getName(); // abecedno
}*/

bool Node::less(Info* a, Info* b) {
    if (!a || !b) return false;
    if (a->getCurrentWaitingTime() != b->getCurrentWaitingTime())
        return a->getCurrentWaitingTime() < b->getCurrentWaitingTime();
    return a->getName() < b->getName();
}

bool Node::equal(Info* a, Info* b) {
    if (!a || !b) return false;
    return a->getName() == b->getName() && a->getCurrentWaitingTime() == b->getCurrentWaitingTime();
}

void Node::addInfo(Info* el) { //kad se dodaje u list
    if (info[0]==nullptr) {
        if (less(el,info[1])) {
            info[0]=el;
        }else {
            if (info[2]==nullptr) {
                info[2]=el;
            }else {
                info[0]=info[1];
                if (less(el,info[2])) {
                    info[1]=el;
                }else {
                    info[1]=info[2];
                    info[2]=el;
                }
            }
        }
    }else {
        if (less(el,info[1])) {
            info[2]=info[1];
            if (less(el,info[0])) {
                info[1]=info[0];
                info[0]=el;
            }else {
                info[1]=el;
            }
        }else {
            info[2]=el;
        }
    }
}

Node *Node::addIntoFullNode(Info *el) {
    Node* parent = findLastFullParent();
    Node* newRoot=nullptr;

    if (parent->getPret()==nullptr) {
        newRoot = new Node(parent->getInfo(1));
        Node* left = new Node(parent->getInfo(0), newRoot,parent->getPointer(0),parent->getPointer(1));
        Node* right = new Node(parent->getInfo(2), newRoot,parent->getPointer(2),parent->getPointer(3));

        newRoot->setPointer(0, left);
        newRoot->setPointer(1, right);

        for (int i = 0; i < 2; i++) {
            if (left->getPointer(i))  left->getPointer(i)->setPret(left);
            if (right->getPointer(i)) right->getPointer(i)->setPret(right);
        }

        if (less(el,left->getInfo(0)))parent = left->getPointer(0);
        else if (less(el,newRoot->getInfo(0)))parent = left->getPointer(1);
        else if (less(el,right->getInfo(0)))parent = right->getPointer(0);
        else parent=right->getPointer(1);
    }

    while (parent!=nullptr) {
        Node* pom=parent->findNextNode(el);
        parent->split();
        parent=pom;
    }
    return newRoot;
}

void Node::deleteLeaf() {
    Node* realBrother=findRealBrother();
    Node* fakeBrother=findFakeBrother();
    Node* pret = getPret();

    if (realBrother) {
        if (realBrother->keyCount() == 3) {
            Info* realBrotherInfo = realBrother->getInfo(2);
            int index=pret->findDeleteInfo(realBrother);
            Info* parentInfo=pret->getInfo(index);
            setInfo(1,parentInfo);
            pret->setInfo(index,realBrotherInfo);
            realBrother->deleteNode(2);
        }else if (realBrother->keyCount() == 2) {
            Info* realBrotherInfo = realBrother->getInfo(1);
            if (realBrother->getInfo(2)) {
                realBrotherInfo=realBrother->getInfo(2);
            }
            int index=pret->findDeleteInfo(realBrother);
            Info* parentInfo=pret->getInfo(index);
            setInfo(1,parentInfo);
            pret->setInfo(index,realBrotherInfo);
            if (realBrother->getInfo(2)) {
                realBrother->deleteNode(2);
            }else {
                realBrother->deleteNode(1);
            }
        }else {
            if (pret->keyCount() == 1) {
                Info* realBrotherInfo = realBrother->getInfo(1);
                pret->setInfo(0,realBrotherInfo);

                pret->setPointer(0, nullptr);
                pret->setPointer(1, nullptr);

                delete realBrother;
                realBrother = nullptr;

            }else if (pret->keyCount() == 2) {
                int index=pret->findDeleteInfo(realBrother);
                int pokazivac=pret->findIndex(realBrother);
                Info* parentInfo=pret->getInfo(index);
                if (pokazivac==0) {
                    pret->setPointer(1, pret->getPointer(2));
                }
                pret->setPointer(2, nullptr);
                realBrother->setInfo(2, parentInfo);
                pret->deleteNode(index);
            }
            else {
                int index=pret->findDeleteInfo(realBrother);
                int pokazivac=pret->findIndex(realBrother);
                Info* parentInfo=pret->getInfo(index);
                if (pokazivac==0) {
                    pret->setPointer(1, pret->getPointer(2));
                    pret->setPointer(2, pret->getPointer(3));
                }
                if (pokazivac==1) {
                    pret->setPointer(2, pret->getPointer(3));
                }
                pret->setPointer(3, nullptr);
                realBrother->setInfo(2, parentInfo);
                pret->deleteNode(index);
            }
        }

    }else if (fakeBrother) {
        if (fakeBrother->keyCount() == 3) {
            Info* fakeBrotherInfo = fakeBrother->getInfo(0);
            int index=pret->findDeleteInfo(this);
            Info* parentInfo=pret->getInfo(index);
            setInfo(1,parentInfo);
            pret->setInfo(index,fakeBrotherInfo);
            fakeBrother->deleteNode(0);
        }else if (fakeBrother->keyCount() == 2) {
            Info* fakeBrotherInfo = fakeBrother->getInfo(0);
            if (fakeBrother->getInfo(2)) {
                fakeBrotherInfo=fakeBrother->getInfo(1);
            }
            int index=pret->findDeleteInfo(this);
            Info* parentInfo=pret->getInfo(index);
            setInfo(1,parentInfo);
            pret->setInfo(index,fakeBrotherInfo);
            if (fakeBrother->getInfo(2)) {
                fakeBrother->deleteNode(1);
            }else {
                fakeBrother->deleteNode(0);
            }
        }else {
            if (pret->keyCount() == 1) {
                Info* fakeBrotherInfo = fakeBrother->getInfo(1);
                pret->setInfo(2,fakeBrotherInfo);

                pret->setPointer(0, nullptr);
                pret->setPointer(1, nullptr);

                delete fakeBrother;
                fakeBrother = nullptr;

            }else if (pret->keyCount() == 2) {
                int index=pret->findDeleteInfo(this);
                int pokazivac=pret->findIndex(this);
                Info* parentInfo=pret->getInfo(index);
                if (pokazivac==0) {
                    pret->setPointer(0, pret->getPointer(1));
                    pret->setPointer(1, pret->getPointer(2));
                }
                pret->setPointer(2, nullptr);
                fakeBrother->setInfo(0, parentInfo);
                pret->deleteNode(index);
            }

            else {
                int index=pret->findDeleteInfo(this);
                int pokazivac=pret->findIndex(this);
                Info* parentInfo=pret->getInfo(index);
                if (pokazivac==0) {
                    pret->setPointer(0, pret->getPointer(1));
                    pret->setPointer(1, pret->getPointer(2));
                    pret->setPointer(2, pret->getPointer(3));
                }

                pret->setPointer(3, nullptr);
                fakeBrother->setInfo(0, parentInfo);
                pret->deleteNode(index);
            }
        }
    }

}


class Tree {
public:
    Tree() {
        root = nullptr;
    }
    ~Tree() {
        freeTree(root);
    }
    void freeTree(Node* node);
    Node* searchNode(Info* el);
    void celaSimulacija1(int t);
    bool loadFromFile(const string filename);
    void addNode(Info* el);
    void deleteInfo(Info* el);
    void print234Tree();
    void printRBTree();
    void printRB(Node* node,int poz);
    void setRoot(Node* node) {
        root = node;
    }
    Node* getRoot() {
        return root;
    }

    Info* findMinInfo();
    void azuriraj(int time);
    void simulacijaKorakPoKorak(int t);
    void celaSimulacija(int t);

private:
    Node* root;
};

void Tree::celaSimulacija1(int t) {
    if (t<1) {
        cout << "Losa vrednost inkrementa " << t <<endl;
        return;
    }

    int w=rand()%1000;


    int time=0;

    stack<Node*> st;
    st.push(getRoot());

    while (!st.empty())
    {
        Node* node=st.top(); st.pop();
        for (int i=0;i<3;i++) {
            if (node->getInfo(i)) {
                time+=node->getInfo(i)->getTimeToComplete();
            }
        }

        for (int i=3; i>=0; i--)
        {
            if (node->getPointer(i)) { st.push(node->getPointer(i));}
        }
    }

    cout << "Stablo je prazno, svi procesi su zavrseni" << endl;

    cout << "Potrebno vreme za izvrsavanje svih procesa " << time + w<< endl;
}

void Tree::freeTree(Node* node) {
    if (node == nullptr)return;
    for (int i = 0; i < 5; i++) {
        freeTree(node->getPointer(i));
    }
    delete node;
}

Node* Tree::searchNode(Info* el) {
    Node* node = root;
    while (node) {
        int idx = node->findInfo(el);
        if (idx != -1) return node;   // FOUND

        if (node->isLeaf()) return node;

        int k = node->keyCount();

        if (k == 1) {
            node = node->less(el, node->getInfo(1))
                 ? node->getPointer(0)
                 : node->getPointer(1);
        }
        else if (k == 2) {
            if (node->getInfo(0)) {
                if (node->less(el, node->getInfo(0)))
                    node = node->getPointer(0);
                else if (node->less(el, node->getInfo(1)))
                    node = node->getPointer(1);
                else
                    node = node->getPointer(2);
            } else {
                if (node->less(el, node->getInfo(1)))
                    node = node->getPointer(0);
                else if (node->less(el, node->getInfo(2)))
                    node = node->getPointer(1);
                else
                    node = node->getPointer(2);
            }
        }
        else { // kljuc pun
            if (node->less(el, node->getInfo(0)))
                node = node->getPointer(0);
            else if (node->less(el, node->getInfo(1)))
                node = node->getPointer(1);
            else if (node->less(el, node->getInfo(2)))
                node = node->getPointer(2);
            else
                node = node->getPointer(3);
        }
    }
    return nullptr;
}

void Tree::addNode(Info* el) {
    if (root==nullptr) {
        root=new Node(el);
        return;
    }
    Node* node = searchNode(el);
    if (node==nullptr) {
        cout << "Info"; el->printInfo(0); cout << "vec postoji";
        return;
    }
    if (node->isFull()) {
        Node* newRoot=node->addIntoFullNode(el);

        if (newRoot) {
            root=newRoot;
        }

        Node* node2= searchNode(el);
        node2->addInfo(el);

    }else {
        node->addInfo(el);
    }
}

bool Tree::loadFromFile(const string filename) {
    ifstream file;
    file.open(filename);
    if (!file.is_open()) {
        cout << "Greska prilikom otvatanja datoteke" << endl;
        file.close();
        return false;
    }
    string line;
    while (getline(file,line)) {
        if (line.length() == 0) break;
        string name;
        int time1,time2;

        int first=line.find(" ");
        int second=line.find(" ",first+1);

        name=line.substr(0,first);
        time1=stoi(line.substr(first+1,second-first-1));
        time2=stoi(line.substr(second+1));
        addNode(new Info(name,time1,time2));
    }
    file.close();
    return true;
}

void Tree::deleteInfo(Info* el) {
    Node* node = searchNode(el);
    int indexx=node->findInfo(el);
    if (indexx == -1) {
        cout << "Info " << el->getName() << " ne postoji" << endl;
        return;
    }

    if (node->isLeaf()) {
        if (node->keyCount() == 1) {
            if (!node->getPret()) {
                cout << "Stablo je prazno" << endl;
                delete root;
                root=nullptr;
                return;
            }
            node->deleteLeaf();

        }else {
            int index=node->findInfo(el);
            node->deleteNode(index);
        }
    }
    else {
        int index = node->findInfo(el);
        Node* successorNode = node->findSledbenik(el);
        if (!successorNode) return;

        int successorIndex = successorNode->findFirstInfo();
        Info* successorInfo = successorNode->getInfo(successorIndex);

        node->setInfo(index, successorInfo);
        successorNode->setInfo(successorIndex, el);

        Node* targetLeaf = successorNode;

        if (targetLeaf->keyCount() == 1) {
            targetLeaf->deleteLeaf();
        }
        else {
            int idx = targetLeaf->findInfo(el);
            targetLeaf->deleteNode(idx);
        }
    }
}

void Tree::print234Tree() {
    if (root==nullptr) {
        cout << "Stablo je prazno" << endl;
        return;
    }

    queue<Node*> q;
    q.push(root);

    while (!q.empty()) {
        int size=q.size();
        while (size--) {
            Node* node=q.front();
            q.pop();
            if (!node->isLeaf()) {
                for (int i=0;i<node->keyCount()+1;i++) {
                    q.push(node->getPointer(i));
                }
            }
            node->printNode();
        }
        cout<<endl;
    }
}
void Tree::printRB(Node* node, int indent) {
    if (!node) return;

    int k = node->keyCount();

    if (k == 1) {
        // LEVO
        printRB(node->getPointer(0), indent + 4);

        cout << string(indent, ' ');
        node->getInfo(1)->printInfo(1); // BLACK
        cout << endl;

        // DESNO
        printRB(node->getPointer(1), indent + 4);
    }

    else if (k == 2) {
        // RB: B black, A red (levo)
        if (node->getInfo(0)) {
            printRB(node->getPointer(0), indent + 4);

            cout << string(indent + 2, ' ');
            node->getInfo(0)->printInfo(0);
            cout << endl;

            printRB(node->getPointer(1), indent + 4);

            cout << string(indent, ' ');
            node->getInfo(1)->printInfo(1);
            cout << endl;

            printRB(node->getPointer(2), indent + 4);
        }else {
            printRB(node->getPointer(0), indent + 4);

            cout << string(indent, ' ');
            node->getInfo(1)->printInfo(1);
            cout << endl;

            printRB(node->getPointer(1), indent + 4);

            cout << string(indent+2, ' ');
            node->getInfo(2)->printInfo(0);
            cout << endl;

            printRB(node->getPointer(2), indent + 4);
        }
    }

    else if (k == 3) {
        // RB: B black, A i C red

        // p0
        printRB(node->getPointer(0), indent + 6);

        cout << string(indent + 4, ' ');
        node->getInfo(0)->printInfo(0); // RED
        cout << endl;

        // p1
        printRB(node->getPointer(1), indent + 6);

        cout << string(indent, ' ');
        node->getInfo(1)->printInfo(1); // BLACK
        cout << endl;

        // p2
        printRB(node->getPointer(2), indent + 6);

        cout << string(indent + 4, ' ');
        node->getInfo(2)->printInfo(0); // RED
        cout << endl;

        // p3
        printRB(node->getPointer(3), indent + 6);
    }
}

void Tree::printRBTree() {
    if (!root) {
        cout << "Stablo je prazno\n";
        return;
    }
    printRB(root, 0);
}

Info* Tree::findMinInfo() {
    Node* root1 = getRoot();
    while (!root1->isLeaf()) {
        root1=root1->getPointer(0);
    }
    if (root1->getInfo(0)) {
        return root1->getInfo(0);
    }
    return root1->getInfo(1);
}

void Tree::simulacijaKorakPoKorak(int t) {
    if (t<1) {
        cout << "Losa vrednost inkrementa vremena " << t <<endl;
        return;
    }

    Info* minInfo=findMinInfo();
    Info* pom=new Info(minInfo->getName(), minInfo->getTimeToComplete(), minInfo->getMaximumWaitingTime());
    pom->setCurrentWaitingTime(minInfo->getCurrentWaitingTime());
    pom->setExecutionTime(minInfo->getExecutionTime());
    deleteInfo(minInfo);

    int delta=min(t, pom->getTimeToComplete()-pom->getExecutionTime());
    cout<<delta<<endl<<endl;
    azuriraj(delta);

    if ((pom->getTimeToComplete()-pom->getExecutionTime()) > t)
    {
        pom->setCurrentWaitingTime(pom->getCurrentWaitingTime()+t);
        pom->setExecutionTime(pom->getExecutionTime()+t);
        addNode(pom);
    }
    else
        delete pom;
}


void Tree::azuriraj(int time) {
    vector<Info*> deleteNodes;
    if (getRoot()->getInfo(1)) return;

    stack< pair<Node*, int> > st;
    st.push({getRoot(), 0});

    while (!st.empty())
    {
        Node* node=st.top().first; int nivo=st.top().second; st.pop();
        for (int i=0;i<3;i++) {
            if (node->getInfo(i)) {
                node->getInfo(i)->setCurrentWaitingTime(node->getInfo(i)->getCurrentWaitingTime()+time);
                if (node->getInfo(i)->getCurrentWaitingTime() >= node->getInfo(i)->getMaximumWaitingTime())
                {
                    deleteNodes.push_back(node->getInfo(i));
                }
            }
        }

        for (int i=3; i>=0; i--)
        {
            if (node->getPointer(i)) { st.push({node->getPointer(i), nivo+1});}
        }
    }

    for (auto process:deleteNodes)
    {
        Info* pom=new Info(process->getName(), process->getTimeToComplete(), process->getMaximumWaitingTime());
        pom->setCurrentWaitingTime(process->getCurrentWaitingTime()%process->getMaximumWaitingTime());
        pom->setExecutionTime(process->getExecutionTime());
        print234Tree();
        deleteInfo(process);
        addNode(pom);
        print234Tree();
    }
}



/*queue<Node*> q;
if (getRoot()->getInfo(1)) {
    q.push(getRoot());
}
vector <Info*> niz;

int razlika=t;
if (minInfo->getExecutionTime() + t>=minInfo->getTimeToComplete()) {
    razlika-= minInfo->getTimeToComplete()-minInfo->getExecutionTime();
    deleteInfo(minInfo);
}else {
    deleteInfo(minInfo);
    minInfo->setExecutionTime(minInfo->getExecutionTime() + t);
    niz.push_back(minInfo);
}

while (!q.empty()) {
    Node* a = q.front();
    q.pop();
    a->dodaj(q,niz,razlika);
}

for (Info* info : niz) {
    if (!minInfo->compare(info))deleteInfo(info);
}

for (Info* info : niz) {
    int newTime=(info->getCurrentWaitingTime()+razlika)%(info->getMaximumWaitingTime());
    info->setCurrentWaitingTime(newTime);
    addNode(info);
}*/

void Tree::celaSimulacija(int t) {
    if (t<1) {
        cout << "Losa vrednost inkrementa " << t <<endl;
        return;
    }

    int ukupnoVreme;

    while (getRoot() && getRoot()->getInfo(1)) {
        ukupnoVreme+=t;
        simulacijaKorakPoKorak(t);
    }
    cout << "Stablo je prazno, svi procesi su zavrseni" << endl;

    cout << "Potrebno vreme za izvrsavanje svih procesa " << ukupnoVreme << endl;
}


/*
void Tree::printRBTree() {
    if (root==nullptr) {
        cout << "Stablo je prazno" << endl;
        return;
    }
    queue<Node*> q;
    q.push(root);
    stack<Info*> st;
    while (!q.empty()) {
        int size=q.size();
        while (size--) {
            Node* node=q.front();
            q.pop();
            while (!st.empty()) {
                Info* info=st.top();
                st.pop();
                info->printInfo(0);
            }
            if (node->isOneKey()) {
                node->getInfo(1)->printInfo(1);
                q.push(node->getPointer(0));
                q.push(node->getPointer(1));
            }
            else if (node->isFull()) {
                node->getInfo(1)->printInfo(1);
                st.push(node->getInfo(0));
                st.push(node->getInfo(2));
                q.push(node->getPointer(0));
                q.push(node->getPointer(1));
                q.push(node->getPointer(2));
                q.push(node->getPointer(3));
            }else {
                node->getInfo(1)->printInfo(1);
                if (node->getInfo(0)) {
                    st.push(node->getInfo(0));
                }else {
                    st.push(node->getInfo(2));
                }
                q.push(node->getPointer(0));
                q.push(node->getPointer(1));
                q.push(node->getPointer(2));
            }
        }
        cout<<endl;
    }
}
*/
/*while (!q.empty()) {
        int size=q.size();
        while (size--) {
            Node* node=q.front();
            q.pop();
            while (!st.empty()) {
                Info* info=st.top();
                st.pop();
                info->printInfo(0);
            }
            if (node->isOneKey()) {
                node->getInfo(1)->printInfo(1);
                q.push(node->getPointer(0));
                q.push(node->getPointer(1));
            }
            else if (node->isFull()) {
                node->getInfo(1)->printInfo(1);
                st.push(node->getInfo(0));
                st.push(node->getInfo(2));
                q.push(node->getPointer(0));
                q.push(node->getPointer(1));
                q.push(node->getPointer(2));
                q.push(node->getPointer(3));
            }else {
                node->getInfo(1)->printInfo(1);
                if (node->getInfo(0)) {
                    st.push(node->getInfo(0));
                }else {
                    st.push(node->getInfo(2));
                }
                q.push(node->getPointer(0));
                q.push(node->getPointer(1));
                q.push(node->getPointer(2));
            }
        }
        cout<<endl;
    }*/

int main() {

    int x,n;
    Tree* t=new Tree();
    bool radi = true;

    /*t->addNode(new Info("A",10,11));
    t->addNode(new Info("B",10,11));
    t->addNode(new Info("D",10,11));
    t->addNode(new Info("E",10,11));
    t->addNode(new Info("C",10,11));
    t->addNode(new Info("F",10,11));
    t->addNode(new Info("G",10,11));
    t->addNode(new Info("I",10,11));
    t->deleteInfo(new Info("G",10,11));
    t->print234Tree();
    t->printRBTree();
    t->deleteInfo(new Info("A",10,11));

    t->print234Tree();
    t->printRBTree();*/

    cout << "Na koji nacin zelite da unesete elemente "<< endl;
    cout << "1) Sami preko tastature "<< endl;
    cout << "2) Preko file-a" << endl;
    cin >> x;

    switch (x) {
        case 1: {
            string name;
            int time1;
            int time2=0;
            while (time2>=0) {
                cout << "Naziv: ";
                cin >> name;
                cout << "Time1: ";
                cin >> time1;
                cout << "Time2: ";
                cin >> time2;

                if (time2>=0) t->addNode(new Info(name,time1,time2));
            }
            break;
        }
        case 2: {
            string filename;
            cout << "Unesite naziv datoteke" << endl;
            cin >>filename;
            if (!t->loadFromFile(filename)) radi=false;
            break;
        }
        default: {
            radi=false;
        }
    }
    while (radi) {
        cout << "Izaberi jednu od opcija" <<endl;
        cout << "1. Ubaci novi kljuc" << endl;
        cout << "2. Izbrisi gosta(tacan naziv,vreme1,vreme2)" << endl;
        cout << "3. Simulacija - jedan korak" <<endl;
        cout << "4. Simulacija - svi koraci" <<endl;
        cout << "5. Ispis 2-3-4 stabla" <<endl;
        cout << "6. Ispis RB stabla" <<endl;
        cout << "ostalo -> Izlaz" <<endl;
        cout << "Izbor:";
        cin >> n;

        switch (n) {
            case 1: {
                string name;
                int time1;
                int time2=0;
                while (time2>=0) {
                    cout << "Naziv: ";
                    cin >> name;
                    cout << "Time1: ";
                    cin >> time1;
                    cout << "Time2: ";
                    cin >> time2;

                    if (time2>=0) t->addNode(new Info(name,time1,time2));
                }
                break;
            }
            case 2: {
                string name;
                int time1;
                int time2=0;
                while (time2>=0) {
                    cout << "Naziv: ";
                    cin >> name;
                    cout << "Time1: ";
                    cin >> time1;
                    cout << "Time2: ";
                    cin >> time2;

                    if (time2>=0) t->deleteInfo(new Info(name,time1,time2));
                }
                break;
            }
            case 3: {
                int time1;
                cout << "Unesite zeljeni inkrement vremena:";
                cin >> time1;
                t->simulacijaKorakPoKorak(time1);
                break;
            }
            case 4:{
                int time1;
                cout << "Unesite zeljeni inkrement vremena:";
                cin >> time1;
                t->celaSimulacija1(time1);
                radi=false;
                break;
            }case 5: {
                t->print234Tree();
                break;
            }
            case 6:{
                t->printRBTree();
                break;
            }
            default: {
                radi=false;
            }
        }
    }

    delete t;
    return 0;
}
