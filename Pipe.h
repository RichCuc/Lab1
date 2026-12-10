#pragma once
#include <iostream> 
#include <string> 
#include <fstream>
class Pipe
{
private:
    bool remontpipe = false;
    std::string namepipe;
    double dlinapipe = 0;
    int mmpipe = 0;
    int id1 = 0;
    int id2 = 0;
public:
    void SetNamepipe(std::string peremennaya);
    void SetDlinapipe(double peremennaya);
    void SetMmpipe(int peremennaya);
    void SetRemontpipe(bool peremennaya);
    bool GetRemontpipe() const;
    std::string GetNamepipe() const;
    double GetDlinapipe() const;
    int GetMmpipe() const;
    double GetWeight() const;
    double GetCapacity() const;
    int GetId1() const { return id1; }
    int GetId2() const { return id2; }
    void SetConnection(int in, int out) { id1 = in; id2 = out; }
};
std::ostream& operator<<(std::ostream& out, const Pipe& pipe);
std::istream& operator>>(std::istream& in, Pipe& pipe);