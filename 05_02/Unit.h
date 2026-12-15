#pragma once

class Selector;

// グリッド上で移動するユニット
class Unit {
public:
    void Init(int id, int x, int y);
    void Update();
    void Draw() const;

    bool Move(int x, int y);
    void MoveEnd(Selector* selector);
    void SetPosition(int x, int y);
    void SetSelected(bool selected) { isSelected_ = selected; }

    int GetMapX() const { return mapX_; }
    int GetMapY() const { return mapY_; }
    int GetId() const { return id_; }

private:
    int mapX_ = 0;
    int mapY_ = 0;
    int id_ = 0;
    bool isSelected_ = false;
};
