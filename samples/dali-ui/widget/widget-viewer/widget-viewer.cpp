/*
 * Copyright (c) 2026 Samsung Electronics Co., Ltd.
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 * http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#include <bundle.h>
#include <message_port.h>
#include <dali-ui-foundation/dali-ui-foundation.h>
#include <dali/dali.h>
#include <dlog.h>
#include <string>
#include <widget_viewer_dali_ui/widget_viewer_dali_ui.h>

#ifdef LOG_TAG
#undef LOG_TAG
#endif
#define LOG_TAG "DALI_WIDGET_SAMPLE"

#define LOG_I(fmt, ...) dlog_print(DLOG_INFO, LOG_TAG, "[VIEWER] " fmt, ##__VA_ARGS__)
#define LOG_E(fmt, ...) dlog_print(DLOG_ERROR, LOG_TAG, "[VIEWER] " fmt, ##__VA_ARGS__)

#define VIEWER_APP_ID "com.samsung.dali.ui.widget-viewer"
#define PROVIDER_APP_ID "com.samsung.dali.ui.widget"
#define WIDGET_ID_CLASS1 "class1@" PROVIDER_APP_ID
#define WIDGET_ID_CLASS2 "class2@" PROVIDER_APP_ID
#define MESSAGE_PORT_NAME "dali_widget_sample_port"

using namespace Dali;
using namespace Dali::Ui;

namespace
{

template<typename WindowType>
auto GetWindowSize(WindowType& window, int) -> decltype(window.GetPositionSize(), Vector2())
{
  auto positionSize = window.GetPositionSize();
  return Vector2(static_cast<float>(positionSize.width), static_cast<float>(positionSize.height));
}

template<typename WindowType>
Vector2 GetWindowSize(WindowType& window, long)
{
  auto size = window.GetSize();
  return Vector2(static_cast<float>(size.GetWidth()), static_cast<float>(size.GetHeight()));
}

template<typename ActorType, typename ObjectType, typename CallbackType>
auto ConnectTouchedSignal(ActorType& actor, ObjectType* object, CallbackType callback, int) -> decltype(actor.TouchEventSignal().Connect(object, callback), void())
{
  actor.TouchEventSignal().Connect(object, callback);
}

template<typename ActorType, typename ObjectType, typename CallbackType>
void ConnectTouchedSignal(ActorType& actor, ObjectType* object, CallbackType callback, long)
{
  actor.TouchedSignal().Connect(object, callback);
}

const char* PointStateToString(PointState::Type state)
{
  switch(state)
  {
    case PointState::DOWN:
    {
      return "DOWN";
    }
    case PointState::UP:
    {
      return "UP";
    }
    case PointState::MOTION:
    {
      return "MOTION";
    }
    case PointState::LEAVE:
    {
      return "LEAVE";
    }
    case PointState::INTERRUPTED:
    {
      return "INTERRUPTED";
    }
    default:
    {
      return "OTHER";
    }
  }
}

} // namespace

class WidgetViewerApp : public ConnectionTracker
{
public:
  WidgetViewerApp(Application& app)
  : mApp(app)
  {
    app.InitSignal().Connect(this, &WidgetViewerApp::OnInit);
    app.TerminateSignal().Connect(this, &WidgetViewerApp::OnTerminate);
  }

  void OnInit(Application app)
  {
    mWindow = app.GetWindow();
    mWindow.SetBackgroundColor(Color::WHITE);
    mWindow.KeyEventSignal().Connect(this, &WidgetViewerApp::OnKeyEvent);

    const Vector2 windowSize = GetWindowSize(mWindow, 0);

    mRootView = View::New();
    mRootView.SetBackgroundColor(Color::WHITE);
    mRootView.SetProperty(Actor::Property::SIZE, windowSize);
    mRootView.SetRequestedWidth(windowSize.x);
    mRootView.SetRequestedHeight(windowSize.y);
    mRootView.SetProperty(Actor::Property::PIVOT, Pivot::CENTER);
    mRootView.SetProperty(Actor::Property::PARENT_ORIGIN, ParentOrigin::CENTER);
    mWindow.Add(mRootView);

    mTitle = Label::New();
    mTitle.SetProperty(Label::Property::TEXT_COLOR, Color::BLACK);
    mTitle.SetProperty(Label::Property::FONT_SIZE, 7.0f);
    mTitle.SetProperty(Label::Property::HORIZONTAL_ALIGNMENT, "CENTER");
    mTitle.SetProperty(Label::Property::MULTI_LINE, true);
    mTitle.SetProperty(Actor::Property::PIVOT, Pivot::TOP_CENTER);
    mTitle.SetProperty(Actor::Property::PARENT_ORIGIN, ParentOrigin::TOP_CENTER);
    mTitle.SetProperty(Actor::Property::POSITION, Vector2(0.0f, 16.0f));
    mTitle.SetProperty(Actor::Property::SIZE, Vector2(windowSize.x, 110.0f));
    mTitle.SetRequestedWidth(windowSize.x);
    mTitle.SetRequestedHeight(110.0f);
    UpdateTitle();
    mRootView.Add(mTitle);

    mFaultText = Label::New("Widget faulted");
    mFaultText.SetProperty(Label::Property::TEXT_COLOR, Color::RED);
    mFaultText.SetProperty(Label::Property::FONT_SIZE, 11.0f);
    mFaultText.SetProperty(Label::Property::HORIZONTAL_ALIGNMENT, "CENTER");
    mFaultText.SetProperty(Label::Property::VERTICAL_ALIGNMENT, "CENTER");
    mFaultText.SetProperty(Label::Property::MULTI_LINE, true);
    mFaultText.SetProperty(Actor::Property::PIVOT, Pivot::CENTER);
    mFaultText.SetProperty(Actor::Property::PARENT_ORIGIN, ParentOrigin::CENTER);
    mFaultText.SetProperty(Actor::Property::SIZE, Vector2(windowSize.x, 180.0f));
    mFaultText.SetRequestedWidth(windowSize.x);
    mFaultText.SetRequestedHeight(180.0f);
    mFaultText.SetProperty(Actor::Property::VISIBLE, false);
    mRootView.Add(mFaultText);

    mWidgetViewManager = Dali::Ui::WidgetViewManager::New(app, VIEWER_APP_ID);

    const std::string encodedBundle = EncodeBundle();

    mWidgetView1 = mWidgetViewManager.AddWidget(WIDGET_ID_CLASS1, encodedBundle, mWidgetWidth, mWidgetHeight, 0.0f);
    mWidgetView1.SetProperty(Actor::Property::PIVOT, Pivot::TOP_LEFT);
    mWidgetView1.SetProperty(Actor::Property::PARENT_ORIGIN, ParentOrigin::TOP_LEFT);
    mWidgetView1.SetProperty(Actor::Property::POSITION, Vector2(80.0f, 150.0f));
    mWidgetView1.SetRequestedWidth(static_cast<float>(mWidgetWidth));
    mWidgetView1.SetRequestedHeight(static_cast<float>(mWidgetHeight));
    ConnectWidgetSignals(mWidgetView1);
    mWindow.Add(mWidgetView1);
    FocusWidget(mWidgetView1, "red", 1);

    AddBlueWidget();
    mBlueCreated = true;

    mBlueToggleTimer = Dali::Timer::New(4000);
    mBlueToggleTimer.TickSignal().Connect(this, &WidgetViewerApp::OnBlueToggleTick);
    SetBlueAutoToggleEnabled(false);

    mPulseAnimation = Animation::New(1.0f);
    KeyFrames keyFrames = KeyFrames::New();
    keyFrames.Add(0.0f, Vector3(1.0f, 1.0f, 1.0f));
    keyFrames.Add(0.5f, Vector3(1.03f, 1.03f, 1.0f));
    keyFrames.Add(1.0f, Vector3(1.0f, 1.0f, 1.0f));
    mPulseAnimation.AnimateBetween(Property(mWidgetView1, Actor::Property::SCALE), keyFrames);
    mPulseAnimation.SetLooping(true);
    mPulseAnimation.Play();
  }

  void OnTerminate(Application)
  {
    if(mBlueToggleTimer)
    {
      mBlueToggleTimer.Stop();
      mBlueToggleTimer.Reset();
    }
    if(mPulseAnimation)
    {
      mPulseAnimation.Stop();
      mPulseAnimation.Reset();
    }
    RemoveWidgetView(mWidgetView1);
    RemoveWidgetView(mWidgetView2);
  }

  void OnKeyEvent(Dali::Window, KeyEvent event)
  {
    LOG_I("Window key event: state=%d keyName=%s keyCode=%d focusedWidget=%d",
          static_cast<int>(event.GetState()),
          event.GetKeyName().CStr(),
          event.GetKeyCode(),
          mFocusedWidgetIndex);

    if(event.GetState() != KeyEvent::DOWN)
    {
      return;
    }

    if(IsKey(event, DALI_KEY_ESCAPE) || IsKey(event, DALI_KEY_BACK))
    {
      mApp.Quit();
    }
    else if(event.GetKeyName() == "1" || event.GetKeyName() == "Return")
    {
      ResizeAndSendMessage();
    }
    else if(event.GetKeyName() == "3")
    {
      FocusWidget(mWidgetView1, "red", 1);
    }
    else if(event.GetKeyName() == "2")
    {
      SetBlueAutoToggleEnabled(!mBlueAutoToggleEnabled);
    }
    else if(event.GetKeyName() == "4")
    {
      FocusBlueWidget();
    }
    else if(event.GetKeyName() == "f" || event.GetKeyName() == "F")
    {
      SendFaultCommand();
    }
  }

private:
  void UpdateTitle()
  {
    const std::string text = std::string("Widget Sample") +
                             "\nTouch widget: color/count | Arrow keys: move focused widget" +
                             "\n1/Return: resize + IPC | 2: auto blue " +
                             (mBlueAutoToggleEnabled ? "on" : "off") +
                             " | 3: focus red | 4: focus blue | F: provider fault";
    mTitle.SetProperty(Label::Property::TEXT, text.c_str());
  }

  void SetBlueAutoToggleEnabled(bool enabled)
  {
    mBlueAutoToggleEnabled = enabled;

    if(mBlueToggleTimer)
    {
      if(enabled)
      {
        mBlueToggleTimer.Start();
      }
      else
      {
        mBlueToggleTimer.Stop();
      }
    }

    UpdateTitle();
    LOG_I("Blue widget auto toggle %s", enabled ? "enabled" : "disabled");
  }

  void AddBlueWidget()
  {
    const std::string encodedBundle = EncodeBundle();
    mWidgetView2 = mWidgetViewManager.AddWidget(WIDGET_ID_CLASS2, encodedBundle, 360, 360, 0.0f);
    mWidgetView2.SetProperty(Actor::Property::PIVOT, Pivot::TOP_LEFT);
    mWidgetView2.SetProperty(Actor::Property::PARENT_ORIGIN, ParentOrigin::TOP_LEFT);
    mWidgetView2.SetProperty(Actor::Property::POSITION, Vector2(500.0f, 170.0f));
    mWidgetView2.SetRequestedWidth(360.0f);
    mWidgetView2.SetRequestedHeight(360.0f);
    ConnectWidgetSignals(mWidgetView2);
    mWindow.Add(mWidgetView2);
    LOG_I("Blue widget added");
  }

  bool OnBlueToggleTick()
  {
    if(mFaulted)
    {
      return false;
    }

    if(mBlueCreated)
    {
      if(mFocusedWidgetIndex == 2)
      {
        LOG_I("Blue widget auto-remove skipped while focused");
        return true;
      }
      RemoveWidgetView(mWidgetView2);
      mBlueCreated = false;
    }
    else
    {
      AddBlueWidget();
      mBlueCreated = true;
    }
    return true;
  }

  void FocusBlueWidget()
  {
    if(!mWidgetView2 && !mFaulted)
    {
      AddBlueWidget();
      mBlueCreated = true;
    }
    FocusWidget(mWidgetView2, "blue", 2);
  }

  void FocusWidget(Dali::Ui::WidgetView widgetView, const char* label, int focusIndex)
  {
    if(mFaulted || !widgetView)
    {
      LOG_I("FocusWidget skipped: label=%s faulted=%d valid=%d", label, mFaulted, static_cast<bool>(widgetView));
      return;
    }

    FocusManager::Get().SetCurrentFocusView(widgetView);
    mFocusedWidgetIndex = focusIndex;
    LOG_I("Focused %s widget for key event test", label);
  }

  void ResizeAndSendMessage()
  {
    if(mFaulted || !mWidgetView1)
    {
      return;
    }

    mWidgetWidth += 120;
    mWidgetHeight += 120;
    if(mWidgetWidth > 760 || mWidgetHeight > 760)
    {
      mWidgetWidth = 360;
      mWidgetHeight = 360;
    }

    LOG_I("Resizing WidgetView1 to %d x %d", mWidgetWidth, mWidgetHeight);
    mWidgetView1.SetProperty(Actor::Property::SIZE, Vector2(static_cast<float>(mWidgetWidth), static_cast<float>(mWidgetHeight)));
    mWidgetView1.SetRequestedWidth(static_cast<float>(mWidgetWidth));
    mWidgetView1.SetRequestedHeight(static_cast<float>(mWidgetHeight));
    FocusWidget(mWidgetView1, "red", 1);

    bundle* b = bundle_create();
    if(b)
    {
      std::string msg = "Viewer resized width:" + std::to_string(mWidgetWidth);
      bundle_add_str(b, "message", msg.c_str());
      message_port_send_message(PROVIDER_APP_ID, MESSAGE_PORT_NAME, b);
      bundle_free(b);
    }
  }

  void SendFaultCommand()
  {
    if(mFaulted)
    {
      return;
    }

    bundle* b = bundle_create();
    if(b)
    {
      bundle_add_str(b, "command", "fault");
      message_port_send_message(PROVIDER_APP_ID, MESSAGE_PORT_NAME, b);
      bundle_free(b);
      LOG_I("Sent fault command");
    }
  }

  void ConnectWidgetSignals(Dali::Ui::WidgetView widgetView)
  {
    ConnectTouchedSignal(widgetView, this, &WidgetViewerApp::OnWidgetViewTouched, 0);
    widgetView.WidgetAddedSignal().Connect(this, &WidgetViewerApp::OnWidgetAdded);
    widgetView.WidgetDeletedSignal().Connect(this, &WidgetViewerApp::OnWidgetDeleted);
    widgetView.WidgetCreationAbortedSignal().Connect(this, &WidgetViewerApp::OnWidgetCreationAborted);
    widgetView.WidgetContentUpdatedSignal().Connect(this, &WidgetViewerApp::OnWidgetContentUpdated);
    widgetView.WidgetFaultedSignal().Connect(this, &WidgetViewerApp::OnWidgetFaulted);
  }

  void RemoveWidgetView(Dali::Ui::WidgetView& view)
  {
    if(view)
    {
      mWidgetViewManager.RemoveWidget(view);
      mWindow.Remove(view);
      view.Reset();
    }
  }

  static Dali::String ExtractWidgetId(Dali::Ui::WidgetView widgetView)
  {
    Dali::Property::Value value = widgetView.GetProperty(Dali::Ui::WidgetView::Property::WIDGET_ID);
    Dali::String          widgetId;
    value.Get(widgetId);
    return widgetId;
  }

  bool OnWidgetViewTouched(Dali::Actor actor, Dali::TouchEvent event)
  {
    Dali::Ui::WidgetView widgetView = Dali::Ui::WidgetView::DownCast(actor);
    if(event.GetPointCount() == 0)
    {
      LOG_I("WidgetView touched: widgetId=%s pointCount=0", widgetView ? ExtractWidgetId(widgetView).CStr() : "unknown");
      return true;
    }

    const Vector2 local  = event.GetLocalPosition(0);
    const Vector2 screen = event.GetScreenPosition(0);
    LOG_I("WidgetView touched: widgetId=%s state=%s pointCount=%u local=(%.1f, %.1f) screen=(%.1f, %.1f) deviceClass=%d deviceSubclass=%d time=%lu",
          widgetView ? ExtractWidgetId(widgetView).CStr() : "unknown",
          PointStateToString(event.GetState(0)),
          event.GetPointCount(),
          local.x,
          local.y,
          screen.x,
          screen.y,
          static_cast<int>(event.GetDeviceClass(0)),
          static_cast<int>(event.GetDeviceSubclass(0)),
          static_cast<unsigned long>(event.GetTime()));
    return true;
  }

  void OnWidgetAdded(Dali::Ui::WidgetView widgetView)
  {
    LOG_I("WidgetAdded: widgetId=%s", ExtractWidgetId(widgetView).CStr());
  }

  void OnWidgetDeleted(Dali::Ui::WidgetView widgetView)
  {
    LOG_I("WidgetDeleted: widgetId=%s", ExtractWidgetId(widgetView).CStr());
  }

  void OnWidgetCreationAborted(Dali::Ui::WidgetView widgetView)
  {
    LOG_E("WidgetCreationAborted: widgetId=%s", ExtractWidgetId(widgetView).CStr());
    ShowFaultState("Widget creation aborted");
  }

  void OnWidgetContentUpdated(Dali::Ui::WidgetView widgetView)
  {
    LOG_I("WidgetContentUpdated: widgetId=%s", ExtractWidgetId(widgetView).CStr());

    Dali::Property::Value val = widgetView.GetProperty(Dali::Ui::WidgetView::Property::CONTENT_INFO);
    Dali::String          contentInfo;
    if(val.Get(contentInfo) && !contentInfo.Empty())
    {
      bundle* b = bundle_decode(reinterpret_cast<const bundle_raw*>(contentInfo.CStr()), static_cast<int>(contentInfo.Size()));
      if(b)
      {
        char* count = nullptr;
        if(bundle_get_str(b, "COUNT", &count) == BUNDLE_ERROR_NONE && count)
        {
          LOG_I("WidgetContentUpdated -> COUNT: %s", count);
        }
        bundle_free(b);
      }
    }
  }

  void OnWidgetFaulted(Dali::Ui::WidgetView widgetView)
  {
    LOG_E("WidgetFaulted: widgetId=%s", ExtractWidgetId(widgetView).CStr());
    ShowFaultState("Widget faulted");
  }

  void ShowFaultState(const char* message)
  {
    if(mFaulted)
    {
      return;
    }

    mFaulted = true;
    if(mBlueToggleTimer)
    {
      mBlueToggleTimer.Stop();
    }
    if(mPulseAnimation)
    {
      mPulseAnimation.Stop();
    }

    if(mWidgetView1)
    {
      mWidgetView1.SetProperty(Actor::Property::VISIBLE, false);
    }
    if(mWidgetView2)
    {
      mWidgetView2.SetProperty(Actor::Property::VISIBLE, false);
    }

    const std::string text = std::string(message) + "\nWidgetView is hidden.\nPress Back to exit.";
    mFaultText.SetProperty(Label::Property::TEXT, text.c_str());
    mFaultText.SetProperty(Actor::Property::VISIBLE, true);
  }

  std::string EncodeBundle()
  {
    std::string encoded;
    bundle*     b = bundle_create();
    if(!b)
    {
      LOG_E("EncodeBundle: bundle_create failed");
      return encoded;
    }
    bundle_add_str(b, "COUNT", "1");

    bundle_raw* raw = nullptr;
    int         len = 0;
    if(bundle_encode(b, &raw, &len) == BUNDLE_ERROR_NONE && raw)
    {
      encoded.assign(reinterpret_cast<const char*>(raw), static_cast<size_t>(len));
      free(raw);
    }
    bundle_free(b);
    return encoded;
  }

  Application&                        mApp;
  Window                              mWindow;
  View                                mRootView;
  Label                               mTitle;
  Label                               mFaultText;
  Animation                           mPulseAnimation;
  Dali::Ui::WidgetViewManager mWidgetViewManager;
  Dali::Ui::WidgetView        mWidgetView1;
  Dali::Ui::WidgetView        mWidgetView2;
  Dali::Timer                         mBlueToggleTimer;
  bool                                mBlueCreated{false};
  bool                                mBlueAutoToggleEnabled{false};
  bool                                mFaulted{false};
  int                                 mWidgetWidth{400};
  int                                 mWidgetHeight{400};
  int                                 mFocusedWidgetIndex{1};
};

__attribute__((visibility("default"))) int main(int argc, char** argv)
{
  Application     application = Application::New(&argc, &argv);
  UiConfig        config = UiConfig::New();
  config.Apply();
  WidgetViewerApp viewer(application);
  application.MainLoop();
  return 0;
}
