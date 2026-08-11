#pragma once

#include "ComponentFactory.h"

/** Register a custom XML layout component.
 *
 *  Put this macro at the bottom of a .cpp file in plugin/src/main/cpp/components/
 *  (one component per file — CMake picks up all .cpp files automatically).
 *
 *  @code
 *  #include <velocity/velocity.h>
 *
 *  class MyWidget : public vj::VelocityComponent { ... };
 *
 *  VELOCITY_COMPONENT (MyWidget, "MyWidget")
 *  @endcode
 *
 *  Then in plugin/src/main/res/layout/layout.xml:
 *  @code
 *  <MyWidget x="10" y="10" width="80" height="24" />
 *  @endcode
 */
#define VELOCITY_COMPONENT(ClassType, XmlTag) \
    REGISTER_VELOCITY_COMPONENT (ClassType, XmlTag)
