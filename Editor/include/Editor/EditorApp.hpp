#pragma once

#include "Tin/Tin.hpp"

class EditorApp final : public Tin::Application {
public:
    EditorApp();
    ~EditorApp();

    void Run() override;
};
