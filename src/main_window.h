#include <imgui.h>
#include <string>
#include <vector>

constexpr float MIN_CONTAINER_SIZE = 200.f;
constexpr float MAX_CONTAINER_SIZE = 600.f;
constexpr float MAX_CANVAS_SIZE = 2000.f;
constexpr ImU32 CONTAINER_COLOR = IM_COL32(0, 0, 0, 100);
constexpr float CONTAINER_ROUNDING = 5.f;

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

  std::vector<Container> m_containers;
};

/*************************************************************************/

struct Container {
  Container(std::string _name, float _x, float _y, float _width, float _height)
      : name(std::move(_name)), x(_x), y(_y), width(_width), height(_height) {}

  void Show() const;

  std::string name;
  float x{0.f}, y{0.f}, width{MIN_CONTAINER_SIZE}, height{MIN_CONTAINER_SIZE};
};

/*************************************************************************/

float randomFloat(float min, float max);
