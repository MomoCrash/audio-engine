#pragma once

#include <string>

class GUI
 {
 public:
     explicit GUI(const char* title);
     virtual ~GUI() = default;

     //=== Global Callbacks ===
     //void SoundStart();

     virtual void Update() = 0;
     virtual void Render() = 0;
    
protected:
    const char* m_name;
 };
