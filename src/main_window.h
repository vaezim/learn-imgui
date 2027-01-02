#include <imgui.h>
#include <map>
#include <string>

constexpr float CONTAINER_WIDTH = 500.f;
constexpr float CONTAINER_HEIGHT = 500.f;
constexpr float MAX_CANVAS_SIZE = 3000.f;
constexpr float GROUP_NODE_PADDING = 10.f;

///////////////////////////////////////////////////////////////////////////
void ShowLearnImGuiFrame();
///////////////////////////////////////////////////////////////////////////

struct Node;
struct Container;

class MainWindow {
public:
    void Show();

private:
    void ShowLeftPanel();
    void ShowRightPanel();

    void AddContainer();
    void AddNode(int groupId);

    std::map<int, Container> m_containers;
};

/*************************************************************************/

struct Node {
    Node(int _id, int _groupId) : id(_id), groupId(_groupId) {
        name = std::string("Node ") + std::to_string(id);
    }

    void Reposition();

    int id;
    int groupId;
    ImVec2 pos;
    ImVec2 size;
    std::string name;
    mutable bool needsPositioning = true;
};

struct Container {
    Container(int _id, ImVec2 _pos) : id(_id), pos(_pos) {
        name = std::string("Container ") + std::to_string(id);
    }

    int id;
    ImVec2 pos;
    std::string name;
    std::map<int, Node> nodes;
    mutable bool isFirstFrame = true;
};

/*************************************************************************/

float RandomFloat(float min, float max);
int MakeNodeId(int groupId, int nodeIdx);
