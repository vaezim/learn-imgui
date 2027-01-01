#include <imgui.h>
#include <string>
#include <vector>

constexpr float CONTAINER_WIDTH = 500.f;
constexpr float CONTAINER_HEIGHT = 500.f;
constexpr float MAX_CANVAS_SIZE = 3000.f;

///////////////////////////////////////////////////////////////////////////
void ShowLearnImGuiFrame();
///////////////////////////////////////////////////////////////////////////

struct Container;

class MainWindow {
public:
    void Show();

private:
    void ShowLeftPanel();
    void ShowRightPanel();

    void AddContainer();
    void AddNode(int groupId);

    std::vector<Container> m_containers;
};

/*************************************************************************/

struct Container {
    Container(int _id, std::string _name, ImVec2 _pos)
        : id(_id), name(_name), pos(_pos) {}

    int id;
    ImVec2 pos;
    std::string name;
    std::vector<int> nodes;
    mutable bool isFirstFrame = true;
};

/*************************************************************************/

float randomFloat(float min, float max);
int MakeNodeId(int groupId, int nodeIdx);
