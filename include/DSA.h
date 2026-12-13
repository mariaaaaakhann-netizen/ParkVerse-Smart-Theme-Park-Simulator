#pragma once
#include <iostream>
#include <string>
using namespace std;
int larger(int a,int b)
{
    if(a>b)return a;
    return b;
}
int absolute(int a)
{
    if(a<0)return -a;
    return a;
}
struct Counts
{
    static int made[8];
    static int freed[8];
    static int active()
    {
        int n=0;
        for(int i=0;i<8;i++)n+=made[i]-freed[i];
        return n;
    }
};
// Counters are defined once in each standalone program.
int Counts::made[8]={0};
int Counts::freed[8]={0};
struct Node
{
    int key,kind,height=1;
    string value;
    Node *next=NULL,*prev=NULL;
    Node(int k,string v,int t)
    {
        key=k;
        kind=t;
        value=v;
        Counts::made[t]++;
    }
    ~Node()
    {
        Counts::freed[kind]++;
    }
};
// Modes: singly, doubly, circular, linked stack, linked queue, hash chain.
class List
{
    // Prevent accidental copying of owning pointers.
    List(const List &other);
    List &operator=(const List &other);
    Node *head=NULL,*tail=NULL;
    int kind;
    public:
        int size=0;
    List(int k=0)
    {
        kind=k;
    }

    ~List()
    {
        clear();
    }
    void push(int k,string v)
    {
        Node *n=new Node(k,v,kind);
        if(!head)head=tail=n;
        else if(kind==3)
        {
            n->next=head;
            head=n;
        }
        else
        {
            tail->next=n;
            if(kind==1)n->prev=tail;
            tail=n;
        }
        if(kind==2)tail->next=head;
        size++;
    }
    Node* at(int i)const
    {
        if(i<0||i>=size)return NULL;
        Node *tmp=head;
        while(i--)tmp=tmp->next;
        return tmp;
    }
    Node* find(int k)const
    {
        Node *p=head;
        for(int i=0;i<size;i++,p=p->next)if(p->key==k)return p;
        return NULL;
    }
    bool erase(int k)
    {
        Node *p=head,*q=NULL;
        for(int i=0;i<size;i++,q=p,p=p->next)
        {
            if(p->key!=k)continue;
            if(q)q->next=p->next;
            else head=p->next;
            if(p==tail)tail=q;
            if(kind==1&&p->next)p->next->prev=q;
            delete p;
            if(--size==0)head=tail=NULL;
            else if(kind==2)tail->next=head;
            return true;
        }
        return false;
    }
    int front()const
    {
        if(head==NULL)return -1;
        return head->key;
    }
    int pop()
    {
        int k=front();
        if(head)erase(k);
        return k;
    }
    void rotate()
    {
        if(kind==2&&head)
        {
            head=head->next;
            tail=tail->next;
        }
    }
    void clear()
    {
        while(head)pop();
    }
    string text()const
    {
        string s;
        Node *p=head;
        for(int i=0;i<size;i++,p=p->next)s+=to_string(p->key)+":"+p->value+"\n";
        return s;
    }
};
// Separate tree nodes use left and right, as in the BST lab.
struct TreeNode
{
    int key,kind,height;
    string value;
    TreeNode *left,*right;
    TreeNode(int k,string v,int t)
    {
        key=k; value=v; kind=t; height=1;
        left=right=NULL;
        Counts::made[t]++;
    }
    ~TreeNode()
    {
        Counts::freed[kind]++;
    }
};
class Tree
{
    Tree(const Tree &other);
    Tree &operator=(const Tree &other);
    TreeNode* root=NULL;
    bool avl;
    int kind;
    static int h(TreeNode*n)
    {
        if(n==NULL)return 0;
        return n->height;
    }
    static void fix(TreeNode*n)
    {
        n->height=1+larger(h(n->left),h(n->right));
    }
    TreeNode* right(TreeNode*y)
    {
        TreeNode *x=y->left;
        y->left=x->right;
        x->right=y;
        fix(y);
        fix(x);
        rotations++;
        return x;
    }
    TreeNode* left(TreeNode*x)
    {
        TreeNode *y=x->right;
        x->right=y->left;
        y->left=x;
        fix(x);
        fix(y);
        rotations++;
        return y;
    }
    TreeNode* balance(TreeNode*n)
    {
        if(!n)return n;
        fix(n);
        if(!avl)return n;
        int b=h(n->left)-h(n->right);
        if(b>1)
        {
            if(h(n->left->right)>h(n->left->left))n->left=left(n->left);
            return right(n);
        }
        if(b<-1)
        {
            if(h(n->right->left)>h(n->right->right))n->right=right(n->right);
            return left(n);
        }
        return n;
    }
    TreeNode* insert(TreeNode*n,int k,string v)
    {
        if(!n)return new TreeNode(k,v,kind);
        if(k<n->key)n->left=insert(n->left,k,v);
        else if(k>n->key)n->right=insert(n->right,k,v);
        else n->value=v;
        return balance(n);
    }
    TreeNode* remove(TreeNode*n,int k)
    {
        if(!n)return n;
        if(k<n->key)n->left=remove(n->left,k);
        else if(k>n->key)n->right=remove(n->right,k);
        else
        {
            if(!n->left||!n->right)
            {
                TreeNode *p=n->left;
                if(p==NULL)p=n->right;
                delete n;
                return p;
            }
            TreeNode *p=n->right;
            while(p->left)p=p->left;
            n->key=p->key;
            n->value=p->value;
            n->right=remove(n->right,p->key);
        }
        return balance(n);
    }
    static void destroy(TreeNode*n)
    {
        if(n)
        {
            destroy(n->left);
            destroy(n->right);
            delete n;
        }
    }
    static void walk(TreeNode*n,int order,string&s)
    {
        if(!n)return;
        if(order==1)s+=to_string(n->key)+" ";
        walk(n->left,order,s);
        if(order==0)s+=to_string(n->key)+" ";
        walk(n->right,order,s);
        if(order==2)s+=to_string(n->key)+" ";
    }
    static void diagram(TreeNode*n,int depth,string&s)
    {
        if(!n)return;
        diagram(n->right,depth+1,s);
        s+=string(depth*3,' ')+to_string(n->key)+" (BF "+to_string(h(n->left)-h(n->right))+")\n";
        diagram(n->left,depth+1,s);
    }
    static bool valid(TreeNode*n)
    {
        return !n||(absolute(h(n->left)-h(n->right))<=1&&n->height==1+larger(h(n->left),h(n->right))&&valid(n->left)&&valid(n->right));
    }
    public:
        int rotations=0;
    Tree(bool a)
    {
        avl=a;
        if(a)kind=6;
        else kind=5;
    }
    ~Tree()
    {
        clear();
    }

    void add(int k,string v)
    {
        root=insert(root,k,v);
    }
    void erase(int k)
    {
        root=remove(root,k);
    }
    TreeNode* find(int k)const
    {
        TreeNode *n=root;
        while(n!=NULL&&n->key!=k)
        {
            if(k<n->key)n=n->left;
            else n=n->right;
        }
        return n;
    }
    void clear()
    {
        destroy(root);
        root=NULL;
    }
    int height()const
    {
        return h(root);
    }
    bool balanced()const
    {
        return valid(root);
    }
    string traversal(int order=0)const
    {
        string s;
        walk(root,order,s);
        return s;
    }
    string structure()const
    {
        string s;
        diagram(root,0,s);
        return s;
    }
};
class ArrayStack
{
    int a[512],n=0;
    public:
        bool push(int x)
    {
        if(n==512)return false;
        a[n++]=x;
        return true;
    }
    int pop()
    {
        if(n==0)return -1;
        n--;
        return a[n];
    }
};
class ArrayQueue
{
    int a[512],head=0,n=0;
    public:
        int size()const
    {
        return n;
    }
    bool push(int x)
    {
        if(n==512)return false;
        a[(head+n++)%512]=x;
        return true;
    }
    int pop()
    {
        if(!n)return -1;
        int x=a[head];
        head=(head+1)%512;
        n--;
        return x;
    }
    int at(int i)const
    {
        if(i<0||i>=n)return -1;
        return a[(head+i)%512];
    }
    bool erase(int x)
    {
        int count=n;
        bool found=false;
        while(count--)
        {
            int y=pop();
            if(y==x&&!found)found=true;
            else push(y);
        }
        return found;
    }
};
class PriorityQueue
{
    int a[512],p[512],n=0;
    public:
        int size()const
    {
        return n;
    }
    bool push(int x,int priority)
    {
        if(n==512)return false;
        int i=n++;
        while(i&&p[i-1]<priority)
        {
            a[i]=a[i-1];
            p[i]=p[i-1];
            i--;
        }
        a[i]=x;
        p[i]=priority;
        return true;
    }
    int at(int i)const
    {
        if(i<0||i>=n)return -1;
        return a[i];
    }
    bool erase(int x)
    {
        for(int i=0;i<n;i++)if(a[i]==x)
        {
            for(int j=i;j<n-1;j++)
            {
                a[j]=a[j+1];
                p[j]=p[j+1];
            }
            n--;
            return true;
        }
        return false;
    }
    int pop()
    {
        int x=at(0);
        if(n)erase(x);
        return x;
    }
};
class HashTable
{
    List* buckets[31];
    public:
        HashTable()
    {
        for(int i=0;i<31;i++)buckets[i]=new List(7);
    }
    ~HashTable()
    {
        for(int i=0;i<31;i++)delete buckets[i];
    }
    int index(int k)const
    {
        return (k%31+31)%31;
    }
    void add(int k,string v)
    {
        erase(k);
        buckets[index(k)]->push(k,v);
    }
    void erase(int k)
    {
        buckets[index(k)]->erase(k);
    }
    Node* find(int k)const
    {
        return buckets[index(k)]->find(k);
    }
};
int linearSearch(const int*a,int n,int x)
{
    for(int i=0;i<n;i++)if(a[i]==x)return i;
    return -1;
}
int binarySearch(const int*a,int n,int x)
{
    int l=0,r=n-1;
    while(l<=r)
    {
        int m=(l+r)/2;
        if(a[m]==x)return m;
        if(a[m]<x)l=m+1;
        else r=m-1;
    }
    return -1;
}
void bubbleSort(int*a,int n)
{
    for(int i=0;i<n;i++)for(int j=1;j<n-i;j++)if(a[j-1]>a[j])
    {
        int tmp=a[j-1];
        a[j-1]=a[j];
        a[j]=tmp;
    }
}
void insertionSort(int*a,int n)
{
    for(int i=1;i<n;i++)
    {
        int x=a[i],j=i;
        while(j&&a[j-1]>x)
        {
            a[j]=a[j-1];
            j--;
        }
        a[j]=x;
    }
}
void mergeSort(int*a,int n)
{
    if(n<2)return;
    int m=n/2;
    mergeSort(a,m);
    mergeSort(a+m,n-m);
    int* t=new int[n];
    int i=0,j=m,k=0;
    while(i<m&&j<n)
    {
        if(a[i]<=a[j])t[k++]=a[i++];
        else t[k++]=a[j++];
    }
    while(i<m)t[k++]=a[i++];
    while(j<n)t[k++]=a[j++];
    for(i=0;i<n;i++)a[i]=t[i];
    delete[]t;
}
class Graph
{
    int w[100][100]=
    {
    };
    int n=0;
    void dfs(int u,bool*seen,string&s)const
    {
        seen[u]=true;
        s+=to_string(u)+" ";
        for(int v=0;v<n;v++)if(w[u][v]&&!seen[v])dfs(v,seen,s);
    }
    public:
        int addVertex()
    {
        if(n==100)return -1;
        int index=n;
        n++;
        return index;
    }
    bool edge(int u,int v,int d)
    {
        if(u<0||v<0||u>=n||v>=n||d<=0)return false;
        w[u][v]=w[v][u]=d;
        return true;
    }
    string DFS(int u)const
    {
        bool seen[100]=
        {
        };
        string s;
        if(u>=0&&u<n)dfs(u,seen,s);
        return s;
    }
    string BFS(int u)const
    {
        bool seen[100]=
        {
        };
        ArrayQueue q;
        string s;
        if(u<0||u>=n)return "";
        q.push(u);
        seen[u]=true;
        while(q.size())
        {
            u=q.pop();
            s+=to_string(u)+" ";
            for(int v=0;v<n;v++)if(w[u][v]&&!seen[v])
            {
                seen[v]=true;
                q.push(v);
            }
        }
        return s;
    }
    int shortest(int u,int target,string&route)const
    {
        route="";
        if(u<0||target<0||u>=n||target>=n)return -1;
        int d[100],p[100];
        bool used[100]=
        {
        };
        for(int i=0;i<n;i++)
        {
            d[i]=1000000000;
            p[i]=-1;
        }
        d[u]=0;
        for(int i=0;i<n;i++)
        {
            int a=-1;
            for(int j=0;j<n;j++)if(!used[j]&&(a<0||d[j]<d[a]))a=j;
            if(a<0||d[a]==1000000000)break;
            used[a]=true;
            for(int v=0;v<n;v++)if(w[a][v]&&d[a]+w[a][v]<d[v])
            {
                d[v]=d[a]+w[a][v];
                p[v]=a;
            }
        }
        if(d[target]==1000000000)return -1;
        ArrayStack st;
        for(int a=target;a!=-1;a=p[a])st.push(a);
        for(int a=st.pop();a!=-1;a=st.pop())
        {
            if(!route.empty())route+=" -> ";
            route+=to_string(a);
        }
        return d[target];
    }
};
