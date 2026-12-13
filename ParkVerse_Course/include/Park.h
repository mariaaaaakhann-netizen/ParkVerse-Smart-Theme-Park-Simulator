#pragma once
#include "DSA.h"
#include <fstream>
struct Visitor
{
    int id=0,points=0,spent=0;
    string name;
    string password="1234";
};
struct Ride
{
    int id=0,price=0,capacity=0,duration=0,completed=0;
    string name;
    bool open=true;
};
class Park
{
    public:
        Visitor visitors[100];
    Ride rides[100];
    int nv=0,nr=0;
    List activity
    {
        0
    },recent
    {
        1
    },schedule
    {
        2
    },history
    {
        3
    },processed
    {
        4
    };
    Tree bst
    {
        false
    },avl
    {
        true
    };
    HashTable hash;
    ArrayStack undo;
    ArrayQueue regular;
    PriorityQueue vip;
    Graph graph;
    int streak=0;
    int queuedRide[101]={};
    int queueVisitor[101]={};
    int queueCount=0;
    int target(int id) const
    {
        for(int i=0;i<queueCount;i++)if(queueVisitor[i]==id)return queuedRide[i];
        return -1;
    }
    bool cancel(int id)
    {
        bool a=regular.erase(id), b=vip.erase(id);
        for(int i=0;i<queueCount;i++)if(queueVisitor[i]==id)
        {
            queueVisitor[i]=queueVisitor[--queueCount];
            queuedRide[i]=queuedRide[queueCount];
            break;
        }
        return a||b;
    }
    Visitor* visitor(int id)
    {
        for(int i=0;i<nv;i++)if(visitors[i].id==id)return &visitors[i];
        return NULL;
    }
    Ride* ride(int id)
    {
        if(!avl.find(id))return NULL;
        for(int i=0;i<nr;i++)if(rides[i].id==id)return &rides[i];
        return NULL;
    }
    bool addVisitor(Visitor v)
    {
        if(nv==100||v.id<=0||v.name.empty()||hash.find(v.id))return false;
        visitors[nv++]=v;
        hash.add(v.id,v.name);
        activity.push(v.id,"Registered "+v.name);
        undo.push(v.id);
        return true;
    }
    bool addRide(Ride r)
    {
        if(nr==100||r.id<=0||r.name.empty()||r.price<0||r.capacity<=0||r.duration<=0||avl.find(r.id))return false;
        rides[nr++]=r;
        bst.add(r.id,r.name);
        avl.add(r.id,r.name);
        schedule.push(r.id,r.name);
        return true;
    }
    bool deleteVisitor(int id)
    {
        for(int i=0;i<nv;i++)if(visitors[i].id==id)
        {
            cancel(id);
            hash.erase(id);
            visitors[i]=visitors[--nv];
            return true;
        }
        return false;
    }
    bool deleteRide(int id)
    {
        for(int i=0;i<nr;i++)if(rides[i].id==id)
        {
            for(int j=queueCount-1;j>=0;j--)if(queuedRide[j]==id)cancel(queueVisitor[j]);
            bst.erase(id);
            avl.erase(id);
            schedule.erase(id);
            rides[i]=rides[--nr];
            return true;
        }
        return false;
    }
    bool join(int id,bool priority,int rideId=1)
    {
        if(!visitor(id)||!ride(rideId)||!ride(rideId)->open||queueCount>=100)return false;
        for(int i=0;i<regular.size();i++)if(regular.at(i)==id)return false;
        for(int i=0;i<vip.size();i++)if(vip.at(i)==id)return false;
        bool ok;
        if(priority)ok=vip.push(id,1);
        else ok=regular.push(id);
        if(ok){queueVisitor[queueCount]=id;queuedRide[queueCount++]=rideId;}
        return ok;
    }
    bool complete(int rideId)
    {
        Ride *r=ride(rideId);
        if(!r||!r->open)return false;
        int id=-1, regularId=-1, vipId=-1;
        for(int i=0;i<regular.size();i++)if(target(regular.at(i))==rideId){regularId=regular.at(i);break;}
        for(int i=0;i<vip.size();i++)if(target(vip.at(i))==rideId){vipId=vip.at(i);break;}
        if(vipId!=-1&&(streak<2||regularId==-1)){id=vipId;streak++;}
        else if(regularId!=-1){id=regularId;streak=0;}
        if(id==-1)return false;
        cancel(id);
        Visitor *v=visitor(id);
        if(!v)return false;
        v->spent+=r->price;
        v->points+=10;
        r->completed++;
        activity.push(id,"Completed "+r->name);
        recent.push(r->id,r->name);
        history.push(r->id,r->name);
        processed.push(id,v->name);
        schedule.rotate();
        return true;
    }
    void seed()
    {
        for(int i=1;i<=30;i++)
        {
            addVisitor(
            {
                i,0,0,"Visitor "+to_string(i)
            });
            addRide(
            {
                i,100+i*10,12,5,0,"Attraction "+to_string(i),true
            });
            graph.addVertex();
            if(i>1)graph.edge(i-2,i-1,20+i);
        }
        for(int i=1;i<=25;i++)
        {
            join(i,false,i);
            complete(i);
        }
    }
    int revenue()const
    {
        int n=0;
        for(int i=0;i<nv;i++)n+=visitors[i].spent;
        return n;
    }
};
// Text records use one line per name or password, so spaces are preserved.
class FileManager
{
public:
    static bool save(const Park &p,const string &path)
    {
        ofstream f(path);
        if(!f)return false;
        f<<"PARKVERSE2\n"<<p.nv<<" "<<p.nr<<" "<<p.streak<<endl;
        for(int i=0;i<p.nv;i++)
        {
            Visitor v=p.visitors[i];
            f<<v.id<<" "<<v.points<<" "<<v.spent<<endl<<v.name<<endl<<v.password<<endl;
        }
        for(int i=0;i<p.nr;i++)
        {
            Ride r=p.rides[i];
            f<<r.id<<" "<<r.price<<" "<<r.capacity<<" "<<r.duration<<" "<<r.completed<<" "<<r.open<<endl<<r.name<<endl;
        }
        const List *lists[4]={&p.activity,&p.recent,&p.history,&p.processed};
        for(int j=0;j<4;j++)
        {
            f<<lists[j]->size<<endl;
            for(int i=0;i<lists[j]->size;i++)
            {
                int pos=i;
                if(j==2)pos=lists[j]->size-1-i;
                Node *tmp=lists[j]->at(pos);
                f<<tmp->key<<endl<<tmp->value<<endl;
            }
        }
        f<<p.regular.size()+p.vip.size()<<endl;
        for(int i=0;i<p.regular.size();i++)f<<p.regular.at(i)<<" 0 "<<p.target(p.regular.at(i))<<endl;
        for(int i=0;i<p.vip.size();i++)f<<p.vip.at(i)<<" 1 "<<p.target(p.vip.at(i))<<endl;
        return bool(f);
    }
    static bool load(Park &p,const string &path)
    {
        ifstream f(path);
        string header;
        getline(f,header);
        if(header!="PARKVERSE2")return false;
        int nv,nr;
        if(!(f>>nv>>nr>>p.streak)||nv<0||nv>100||nr<0||nr>100)return false;
        for(int i=0;i<nv;i++)
        {
            Visitor v;
            if(!(f>>v.id>>v.points>>v.spent))return false;
            f.ignore(10000,'\n');
            getline(f,v.name);
            getline(f,v.password);
            if(!p.addVisitor(v))return false;
        }
        for(int i=0;i<nr;i++)
        {
            Ride r;
            if(!(f>>r.id>>r.price>>r.capacity>>r.duration>>r.completed>>r.open))return false;
            f.ignore(10000,'\n');
            getline(f,r.name);
            if(!p.addRide(r))return false;
            p.graph.addVertex();
            if(i)p.graph.edge(i-1,i,21+i);
        }
        p.activity.clear();
        List *lists[4]={&p.activity,&p.recent,&p.history,&p.processed};
        for(int j=0;j<4;j++)
        {
            int count;
            if(!(f>>count)||count<0)return false;
            for(int i=0;i<count;i++)
            {
                int key;
                string value;
                if(!(f>>key))return false;
                f.ignore(10000,'\n');
                getline(f,value);
                lists[j]->push(key,value);
            }
        }
        int count;
        if(!(f>>count)||count<0||count>100)return false;
        for(int i=0;i<count;i++)
        {
            int id,priority,rideId;
            if(!(f>>id>>priority>>rideId))return false;
            if(!p.join(id,priority==1,rideId))return false;
        }
        return true;
    }
};
