#include<iostream>
#include "Park.h"
using namespace std;

int ReadInt(string message)
{
    int n;
    while(true)
    {
        cout<<message;
        if(cin>>n)
        {
            cin.ignore(10000,'\n');
            return n;
        }
        if(cin.eof())return 0;
        cin.clear();
        cin.ignore(10000,'\n');
        cout<<"Enter a valid number.\n";
    }
}
string ReadText(string message)
{
    string s;
    cout<<message;
    getline(cin,s);
    return s;
}
void DisplayRides(Park &p)
{
    cout<<"\nID | Attraction | Price | Capacity | Minutes | Completed | Status\n";
    for(int i=0;i<p.nr;i++)
    {
        Ride r=p.rides[i];
        cout<<r.id<<" | "<<r.name<<" | "<<r.price<<" | "<<r.capacity<<" | "<<r.duration<<" | "<<r.completed<<" | "<<"";
        if(r.open)cout<<"Open"<<endl;
        else cout<<"Closed"<<endl;
    }
}
void DisplayVisitor(Visitor *v)
{
    if(v==NULL)cout<<"Visitor not found\n";
    else cout<<v->id<<" | "<<v->name<<" | Points: "<<v->points<<" | Spent: "<<v->spent<<endl;
}
void Leaderboard(Park &p)
{
    int order[100];
    for(int i=0;i<p.nv;i++)order[i]=i;
    for(int i=1;i<p.nv;i++)
    {
        int tmp=order[i],j=i-1;
        while(j>=0&&p.visitors[order[j]].points<p.visitors[tmp].points)
        {
            order[j+1]=order[j];
            j--;
        }
        order[j+1]=tmp;
    }
    for(int i=0;i<p.nv&&i<10;i++)DisplayVisitor(&p.visitors[order[i]]);
}
void Navigation(Park &p)
{
    // Build a simple walking network from current attractions.
    Graph graph;
    for(int i=0;i<p.nr;i++)
    {
        graph.addVertex();
        cout<<i<<" : "<<p.rides[i].name<<endl;
        if(i>0)graph.edge(i-1,i,20+i);
        if(i>2)graph.edge(i-3,i,65);
    }
    int a=ReadInt("Start vertex: "),b=ReadInt("Destination vertex: ");
    string route;
    int d=graph.shortest(a,b,route);
    cout<<"BFS: "<<graph.BFS(a)<<"\nDFS: "<<graph.DFS(a)<<endl;
    if(d<0)cout<<"No route\n";
    else cout<<"Shortest route: "<<route<<" | "<<d<<" metres\n";
}
void Demonstration(Park &p)
{
    cout<<"\nDSA NODE VERIFICATION\n";
    string names[]={"Singly list","Doubly list","Circular list","Linked stack","Linked queue","BST","AVL","Hash chains"};
    for(int i=0;i<8;i++)cout<<names[i]<<": created "<<Counts::made[i]<<", deleted "<<Counts::freed[i]<<", active "<<Counts::made[i]-Counts::freed[i]<<endl;
    cout<<"Total active: "<<Counts::active()<<"\nBST height: "<<p.bst.height()<<"\nAVL height: "<<p.avl.height()<<"\nAVL rotations: "<<p.avl.rotations<<"\nAVL balanced: "<<p.avl.balanced()<<endl;
    cout<<"AVL inorder: "<<p.avl.traversal(0)<<"\nPreorder: "<<p.avl.traversal(1)<<"\nPostorder: "<<p.avl.traversal(2)<<"\n"<<p.avl.structure();
    Tree stress(true);
    int before=Counts::active();
    for(int i=1;i<=200;i++)stress.add(i,"Test attraction "+to_string(i));
    cout<<"Stress nodes: "<<Counts::active()-before<<" | Balanced: "<<stress.balanced()<<endl;
    for(int i=1;i<=200;i++)stress.erase(i);
    cout<<"Stress cleanup: "<<Counts::active()-before<<endl;
}
void Dashboard(Park &p)
{
    int completed=0, best=-1;
    cout<<"Visitors: "<<p.nv<<" | Rides: "<<p.nr<<" | Revenue from current visitors: "<<p.revenue()<<endl;
    cout<<"Regular queue: "<<p.regular.size()<<" | VIP queue: "<<p.vip.size()<<endl;
    for(int i=0;i<p.nr;i++)
    {
        Ride r=p.rides[i];
        completed+=r.completed;
        if(best<0||r.completed>p.rides[best].completed)best=i;
        cout<<r.name<<" | Completed: "<<r.completed<<" | Estimated revenue at current price: "<<r.completed*r.price<<endl;
    }
    cout<<"Completed rides: "<<completed<<endl;
    if(best>=0)cout<<"Most popular: "<<p.rides[best].name<<endl;
}
int main()
{
    Park p;
    if(!FileManager::load(p,"park-data-v2.txt"))p.seed();
    cout<<"Welcome to ParkVerse\n";
    while(true)
    {
        cout<<"\n1 Admin login  2 Visitor login  3 Register  0 Exit\n";
        int choice=ReadInt("Choice: ");
        if(choice==0)break;
        if(choice==3)
        {
            Visitor v;
            v.id=ReadInt("New ID: ");v.name=ReadText("Name: ");v.password=ReadText("Password: ");
            {
                    if(!v.password.empty()&&p.addVisitor(v))cout<<"Registered\n";
                    else cout<<"Invalid or duplicate\n";
                }
        }
        else if(choice==1||choice==2)
        {
            bool admin=choice==1;
            int id=0;
            if(!admin)id=ReadInt("Visitor ID: ");
            string pass=ReadText("Password: ");
            Visitor *v=p.visitor(id);
            if((admin&&pass!="admin123")||(!admin&&(v==NULL||v->password!=pass)))
            {
                cout<<"Login failed\n";continue;
            }
            while(true)
            {
                cout<<"\n1 Rides  2 Profile/Search  3 Join queue  4 Cancel queue  5 Navigation  6 Leaderboard  7 Activity\n";
                if(admin)cout<<"8 Add ride  9 Delete ride  10 Update ride  11 Process queue  12 Delete visitor  13 Dashboard  14 DSA demo  15 Undo registration\n";
                cout<<"16 Update visitor name  0 Logout\n";
                int c=ReadInt("Choice: ");
                if(c==0)break;
                if(c==1)DisplayRides(p);
                else if(c==2)
                {
                    int k=id;
                    if(admin)k=ReadInt("Visitor ID: ");
                    DisplayVisitor(p.visitor(k));
                }
                else if(c==3)
                {
                    int k=id;
                    if(admin)k=ReadInt("Visitor ID: ");
                    int r=ReadInt("Ride ID: ");
                    bool vip=ReadInt("VIP? 1=yes: ")==1;
                    {
                    if(p.join(k,vip,r))cout<<"Queued\n";
                    else cout<<"Cannot join\n";
                }
                }
                else if(c==4)
                {
                    int k=id;
                    if(admin)k=ReadInt("Visitor ID: ");
                    {
                    if(p.cancel(k))cout<<"Cancelled\n";
                    else cout<<"Not queued\n";
                }
                }
                else if(c==5)Navigation(p);
                else if(c==6)Leaderboard(p);
                else if(c==7)
                {
                    for(int i=0;i<p.activity.size;i++)
                    {
                        Node *tmp=p.activity.at(i);
                        if(admin||tmp->key==id)cout<<tmp->key<<": "<<tmp->value<<endl;
                    }
                }
                else if(c==16)
                {
                    int k=id;
                    if(admin)k=ReadInt("Visitor ID: ");
                    Visitor *tmp=p.visitor(k);
                    if(tmp!=NULL)
                    {
                        string name=ReadText("New name: ");
                        if(!name.empty()){tmp->name=name;p.hash.add(tmp->id,name);}
                    }
                }
                else if(admin)
                {
                    if(c==8)
                    {
                        Ride r;r.id=ReadInt("Ride ID: ");r.name=ReadText("Name: ");r.price=ReadInt("Price: ");r.capacity=ReadInt("Capacity: ");r.duration=ReadInt("Minutes: ");
                        {
                    if(p.addRide(r))cout<<"Added\n";
                    else cout<<"Invalid ride\n";
                }
                    }
                    else if(c==9){
                    if(p.deleteRide(ReadInt("Ride ID: ")))cout<<"Deleted\n";
                    else cout<<"Not found\n";
                }
                    else if(c==10)
                    {
                        Ride *r=p.ride(ReadInt("Ride ID: "));
                        if(r!=NULL)r->open=ReadInt("Open? 1=yes: ")==1;
                    }
                    else if(c==11){
                    if(p.complete(ReadInt("Ride ID: ")))cout<<"Completed\n";
                    else cout<<"Cannot process\n";
                }
                    else if(c==12)p.deleteVisitor(ReadInt("Visitor ID: "));
                    else if(c==13)Dashboard(p);
                    else if(c==14)Demonstration(p);
                    else if(c==15){
                    if(p.deleteVisitor(p.undo.pop()))cout<<"Registration undone\n";
                    else cout<<"Nothing to undo\n";
                }
                }
                if(!FileManager::save(p,"park-data-v2.txt"))cout<<"Save failed\n";
            }
        }
        if(!FileManager::save(p,"park-data-v2.txt"))cout<<"Save failed\n";
    }
    return 0;
}
