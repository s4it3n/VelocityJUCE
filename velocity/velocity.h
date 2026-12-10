/*******************************************************************************
BEGIN_JUCE_MODULE_DECLARATION

  ID:               velocity
  vendor:           SÀITĒN
  version:          0.1.0
  name:             VelocityJUCE Core Engine
  description:      Declarative XML UI layout engine for JUCE.
  dependencies:     juce_gui_basics, juce_gui_extra, juce_audio_processors

 END_JUCE_MODULE_DECLARATION
 *******************************************************************************/

#pragma once

#include <juce_gui_basics/juce_gui_basics.h>
#include <juce_gui_extra/juce_gui_extra.h>
#include <juce_audio_processors/juce_audio_processors.h>

#include "AttachmentPool.h"
#include "LayoutContext.h"
#include "MediaResources.h"
#include "theme/VelocityLookAndFeel.h"
#include "layout/VelocityComponent.h"
#include "ComponentFactory.h"
#include "RegisterComponent.h"
#include "layout/FlexLayout.h"
#include "layout/KnobComponent.h"
#include "layout/ButtonComponent.h"
#include "layout/SwitchComponent.h"
#include "layout/DebugChromeBar.h"
#include "layout/LabelComponent.h"
#include "layout/ImageComponent.h"
#include "layout/ComboBoxComponent.h"
#include "layout/PanelComponent.h"
#include "layout/VelocityWidget.h"
#include "VelocityLayout.h"
#include "VelocityEditor.h"
#include "VelocityProcessor.h"

namespace vj
{
    void registerBuiltinComponents();
    void ensureBuiltinComponentsRegistered();
}
