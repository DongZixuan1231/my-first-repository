#include <iostream>
#include <string>
#include <queue>
#include <chrono>
#include <iomanip>
#include <ctime>
#include <iterator>
#include <windows.h>
using namespace std;
using namespace chrono;
struct user{
    string id;
    time_point<system_clock> starttime;
};
struct shower{
    int num;
    bool isEmpty;
    user* u;
};
class BathManager
{
    public:
    queue<user> q;
    vector<shower> s;
    BathManager(){
        s.resize(shower_num);
        for(int i=0;i<shower_num;i++){s[i].num=i+1; s[i].u=NULL; s[i].isEmpty=true;}
        currentcalling=NULL;
    }
    int find(const string&id){//根据id找出用户在队伍的位置
        queue<user> q2=q;
        int pos=1;
        while(!q2.empty()){
            if(q2.front().id==id) return pos;
            else {q2.pop(); pos++;}
        }
        return 0;
    }
    void joinqueue(){//排队
        cout<<"请输入id:";
        user u; cin>>u.id;
        if(find(u.id)==0){
            q.push(u);
            cout<<"排队成功，前面还有"<<q.size()-1<<"人"<<endl;
        }else{cout<<"请勿重复排队"<<endl;}
        system("pause");
    }
    int EmptyShower(){
        int sum=0;
        for(int i=0;i<shower_num;i++)
            if(s[i].isEmpty==true) sum++;
        return sum;
    }
    void call(){
        if(EmptyShower()>0&&q.size()>0&&currentcalling==NULL){
            cout<<"请"<<q.front().id<<"在"<<currentTimeout<<"s内前往浴室"<<endl;
            q.front().starttime=system_clock::now();
            // currentcalling=q.front();错误 q.front()返回队首元素的引用user&
            //若队内销毁元素再使用currentcalling，变成悬空指针，应该复制数据，new一个user对象
            currentcalling=new user;
            currentcalling->id=q.front().id; currentcalling->starttime=q.front().starttime;
        }
    }
    void confirm(){
        if(currentcalling==NULL){
            cout<<"当前无叫号，无法确认"<<endl;
            return;
        }
        string id;
        cout<<"输入你的id:"; cin>>id;
        if(id!=currentcalling->id) cout<<"id不匹配，重新输入"<<endl;
        else{
            int i=0; 
            for(i=0;i<shower_num;i++)
                if(s[i].isEmpty==true) break;
            cout<<"请进入"<<i+1<<"号淋浴间"<<endl;
            s[i].isEmpty=false; s[i].u=currentcalling;
            totalServed++;
            q.pop();
            currentcalling=NULL;
            cout<<"已进入，开始洗浴。";
        }
        system("pause");
    }
    void release(){
        cout<<"请输入id:";
        string id; cin>>id;
        int i;
        for(i=0;i<shower_num;i++){
            if(s[i].isEmpty==false&&s[i].u->id==id){//s[i].isEmpty防止s[i].u为空，访问id崩溃
                s[i].isEmpty=true;
                if(s[i].u!=NULL){delete s[i].u; s[i].u=NULL;}
                cout<<"隔间"<<i+1<<"释放成功！"<<endl;
                system("pause");
                return;
            }
        }
        cout<<"未找到该用户，请检查id是否正确"<<endl;
        system("pause");
    }
    void position(){
        string id;
        cout<<"请输入id:"; cin>>id;
        int pos=find(id);
        if(pos==0){
            cout<<"您不在队列中"<<endl;
        }else{
            cout<<"您前面还有"<<pos-1<<"人"<<endl;
        }
        system("pause");
    }
    void tick(){
        //检查是否超时
        if(currentcalling!=NULL){
            auto nowtime=system_clock::now();
            auto elapsed=duration_cast<seconds>(nowtime-currentcalling->starttime).count();
            if(elapsed>=currentTimeout){
                cout<<"用户"<<currentcalling->id<<"超时未进入，已跳过！"<<endl;
                //打印真实时间日志
                time_t logTime=system_clock::to_time_t(system_clock::now());
                string timeStr=ctime(&logTime);
                timeStr.pop_back();//去掉ctime自带的换行符
                lastLog="[系统]"+timeStr+"|用户"+currentcalling->id+"超时未响应("+to_string(currentTimeout)+"s),已自动跳过。";
                if(!q.empty()) q.pop();
                delete currentcalling;
                currentcalling=NULL;
            }
        }
        //尝试叫号
        call();
    }
    //显示状态
    void showStatus(){
        system("cls");
        cout<<"-------------智能澡堂管理系统-------------"<<endl;
        cout<<"空闲淋浴间："<<EmptyShower()<<endl;
        cout<<"排队人数："<<q.size()<<endl;
        if(!lastLog.empty()){ cout<< lastLog << endl;}
        if(currentcalling!=NULL){
            auto now=system_clock::now();
            auto elapsed=duration_cast<seconds>(now-currentcalling->starttime).count();
            cout<<"正在呼叫"<<currentcalling->id<<endl;
            int remain=(currentTimeout-elapsed>=0)?currentTimeout-elapsed:0;
            cout<<"还剩"<<remain<<"秒"<<endl;
        }else{
            cout<<"当前无叫号"<<endl;
        }
    }
    void showStats(){
        cout<<"------系统运营统计------"<<endl;
        cout<<"自启动以来总服务人数："<<totalServed<<"人"<<endl;
        cout<<"当前隔间总数："<<shower_num<<"个"<<endl;
        system("pause");
    }
    ~BathManager(){
        if(currentcalling!=NULL) delete currentcalling;
        for(int i=0;i<shower_num;i++){
            if(s[i].u!=NULL) { delete s[i].u; s[i].u=NULL;}
        }
        //或for(auto&sh:s) if(sh.u) delete sh.u;
    }
    user* currentcalling;
    static int totalServed;
    private:
    static const int shower_num=60;//固定隔间数
    int currentTimeout=5;//超时秒数
    string lastLog;//系统最新消息
};
int BathManager::totalServed = 0;
int main()
{
    SetConsoleOutputCP(CP_UTF8);
    BathManager manager;
    int choice;
    while(true){
        manager.tick();
        manager.showStatus();
        cout<<"1.排队 2.确认进入 3.释放隔间 4.查看我的位置 5.退出 6.系统统计"<<endl;
        cout<<"请选择：";
        cin>>choice;
        switch (choice){
            case 1: manager.joinqueue(); break;
            case 2: manager.confirm(); break;
            case 3: manager.release(); break;
            case 4: manager.position(); break;
            case 5: cout<<"再见"<<endl; return 0;
            case 6: manager.showStats(); break;
            default: cout<<"系统无法识别"<<endl;
        }
    }
    

    return 0;
}