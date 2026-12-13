#include "Park.h"
#include <iostream>
int failures=0;
void check(bool result)
{
    if(!result)
    {
        cout<<"Test failed"<<endl;
        failures++;
    }
}
int main()
{
    {
        Park p;
        p.seed();
        cout<<"Active nodes: "<<Counts::active()<<'\n';
        check(Counts::active()>=150);
        check(p.avl.balanced());
        check(p.bst.height()==30);
        check(p.avl.height()<10);
        p.deleteRide(15);
        check(!p.avl.find(15)&&p.avl.balanced());
        check(p.hash.find(1));
        string route;
        check(p.graph.shortest(0,2,route)==45);
        check(route=="0 -> 1 -> 2");
        check(p.graph.BFS(0)==p.graph.DFS(0));
        int a[]=
        {
            4,1,3,2
        };
        mergeSort(a,4);
        check(binarySearch(a,4,3)==2);
        int b[]=
        {
            3,2,1
        };
        bubbleSort(b,3);
        check(b[0]==1);
        int c[]=
        {
            2,3,1
        };
        insertionSort(c,3);
        check(c[0]==1);
        check(linearSearch(c,3,3)==2);
        check(p.join(1,true));
        check(!p.join(1,false));
        check(p.complete(1));
        check(FileManager::save(p,"test-data.txt"));
        Park q;
        check(FileManager::load(q,"test-data.txt"));
        check(q.nv==p.nv&&q.nr==p.nr&&q.revenue()==p.revenue());
        for(int i=0;i<8;i++)cout<<i<<": allocated "<<Counts::made[i]<<", freed "<<Counts::freed[i]<<'\n';
    }
    {
        Tree testTree(true);
        for(int i=1;i<=200;i++)
            testTree.add(i,"Stress attraction "+to_string(i));
        check(Counts::active()==200);
        check(testTree.balanced());
        for(int i=1;i<=200;i+=2)
            testTree.erase(i);
        check(Counts::active()==100);
        check(testTree.balanced());
        cout<<"200-node AVL stress test passed.\n";
    }
    check(Counts::active()==0);
    cout<<"Test run finished; inspect failure count.\n";
    cout<<"Failures: "<<failures<<endl;
    return failures;
}
