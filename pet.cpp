#include <iostream> 
#include <string>
using namespace std;

class Pet {
protected:
    string name;
    string type;
    int age;
    int happiness; 
    int hunger;
    int energy;
        
public://用pubulic和proteced等体现封装 
    Pet(string n, int a)
    {
        name = n;
        age = a;
        happiness = 80;
        hunger = 30;
        energy = 90;
    }
        
    void eat()
    {
    if (hunger==0) cout<<name<<"一点也不饿。"<<endl;
    else {
        cout<<name<<"正在吃。"<<endl;
        hunger -=20;
        happiness +=5;
        if (hunger<=0) hunger=0;
        if (happiness>=100) happiness=100;
        cout<<name<<"吃饱了。"<<endl;
    } 
    } 
    
    virtual void makeSound() 
    {
        cout<<"宠物发出了叫声。"<<endl; 
    }
    
    void play()
    {
    
    if (hunger>=60) {
        cout<<name<<"有点饿了，不想玩了。"<<endl; 
    }
    else if (energy<=40) {
        cout<<name<<"有点累了，不想玩了。"<<endl; 
    }
    else
    {
        
        hunger +=10;
        happiness +=20;
        energy -=15;
        if (happiness>100) happiness=100;
        if (hunger > 100)hunger = 100;
        if (energy < 0) energy = 0;
        makeSound();
        cout<<name<<"玩的很开心。"<<endl; 
    } 
    }
    
    void sleep()
    {
    if (energy==100) cout<<name<<"精力充足，不想睡呀。"<<endl;
    else if (hunger>=80) cout<<name<<"饿得睡不着，想吃点东西。"<<endl;
    else{
        energy=100;
        happiness+=20;
        if (happiness>=100) happiness=100;
        cout<<name<<"睡了个好觉。"<<endl;
     }     
    }
    
    void showStatus()
    {    
    cout << "===== 宠物状态 =====" << endl;
    cout << "名字：" << name << endl;
    cout << "年龄：" << age << endl;
    cout << "种类：" << type << endl;
    cout << "心情值：" << happiness << endl;
    cout << "饥饿值：" << hunger << endl;
    cout << "精力值：" << energy << endl; 
     } 
     
    virtual ~Pet(){}
    
};

class Dog:public Pet//体现继承 
{
public:
    Dog(string n, int a):Pet(n,a)
    {type="小狗";}
        void makeSound()override//体现多态 
        {
            cout<<"汪汪！"<<endl; 
        }
    
};

class Cat:public Pet
{
public:
    Cat(string n, int a):Pet(n,a)
    {type="小猫";}
        void makeSound()override
        {
            cout<<"喵喵！"<<endl; 
        }
    
};

class Duck:public Pet
{
public:
    Duck(string n, int a):Pet(n,a)
    {type="小鸭";}
        void makeSound()override 
        {
            cout<<"嘎嘎！"<<endl; 
        }
        
};    

int main()
{
    int choice;
    int Petage;
    string Petname; 
    Pet*p=NULL;
    while(true){
        cout<<"输入你想选择的宠物的标号\n1.小猫\n2.小狗\n3.小鸭"<<endl;
        cin>>choice; 
        if(choice==1||choice==2||choice==3) {
            break;
        }
        cout<<"输入错误，请重新输入。"<<endl;
    }
    cout<<"你已经成功领养了一只宠物，请说出他的名字和年龄吧!"<<endl;
    cout<<"名字:"<<endl; 
    cin>>Petname;
    cout<<"年龄:"<<endl; 
    cin>>Petage; 
    switch(choice)
    {
        case 1:
            p = new Cat(Petname,Petage);
            break;
        case 2:
            p = new Dog(Petname,Petage);
            break;
        case 3:
            p = new Duck(Petname,Petage);
            break;
     } 
    while (true){
    int action;
    cout << "\n===== 宠物照顾菜单 =====" << endl;
    cout << "1. 喂食" << endl;
    cout << "2. 玩耍" << endl;
    cout << "3. 睡觉" << endl;
    cout << "4. 查看状态" << endl;
    cout << "0. 退出游戏" << endl;
    cout << "请输入你的选择：";
    cin >> action;
    if (action == 0)
    {
    cout << "游戏结束！" << endl;
    break;
    }

    switch (action)
    {
    case 1:
        p->eat();
        break;

    case 2:
        p->play();
        break;

    case 3:
        p->sleep();
        break;

    case 4:
        p->showStatus();
        break;

    default:
        cout << "输入错误，请重新选择！" << endl;
}
}
        
    delete p;
    p=NULL; 
    return 0; 
}