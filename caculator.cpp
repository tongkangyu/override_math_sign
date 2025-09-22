#include<iostream>

using namespace std;

class basepoint
{
    public:
    int m_num1;
    int m_num2;
    char sign;
    virtual void getresult() = 0;
    virtual ~basepoint(){}; //虚析构，不要忘了
};

class funp : public basepoint
{
    public:
    void getresult()
    {
        cout << "结果是 " << m_num1 + m_num2 << endl;
    }
};

class funm : public basepoint
{
    public:
    void getresult()
    {
        cout << "结果是 " << m_num1 - m_num2 << endl;
    }
};

class funt : public basepoint
{
    public:
    void getresult()
    {
        cout << "结果是 " << m_num1 * m_num2 << endl;
    }
};

class fund : public basepoint
{
    public:
    void getresult()
    {
        if(m_num2)
        {
            cout << "结果是 " << m_num1 / m_num2 << endl;
        }
        else
        {
            cout << "不符合规定，分母为0" << endl;
        }
    }
};

basepoint* fac(const char sign)  //多态的核心
{
    switch(sign)
    {
        case '+':
        return new funp();
        case '-':
        return new funm();
        case '*':
        return new funt();
        case '/':
        return new fund();
        default:
        return nullptr;
    }
}

void input()
{
    tag:cout << "请按照形如15 + 15的形式输入" << endl;
    int tempa,tempb;char tempsign;
    
    if((cin >> tempa >> tempsign >> tempb))
    {
        ;
    }
    else
    {
        cin.clear();
        cin.ignore(1000,'\n');
        goto tag;
    }
    
    basepoint* p = fac(tempsign);    //父类的引用或者指针指向子类
    if(!p)
    {
        cout << "未输入符号，重试" << endl;
       
        goto tag;
    }
    p->m_num1 = tempa;
    p->m_num2 = tempb;
    p->getresult();
    delete p;  //申请了内存记得删
    return;
}

int main()
{
    input();

    return 0;
}