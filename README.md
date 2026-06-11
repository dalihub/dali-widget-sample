# dali-widget-sample

DALi native C++ widget samples for Tizen.

## Samples

| Sample | Provider | Viewer | Purpose |
|--------|----------|--------|---------|
| [widget-simple](samples/widget-simple/) | `com.samsung.dali.widget-simple` | `com.samsung.dali.widget-simple-viewer` | Minimal provider/viewer flow. |
| ★ [widget](samples/widget/) | `com.samsung.dali.widget` | `com.samsung.dali.widget-viewer` | Integrated manual test for resize, ContentInfo, IPC, input, add/remove, and fault handling. |
| [widget-component](samples/widget-component/) | `com.samsung.dali.widget-app-component` | `com.samsung.dali.widget-viewer-component` | CBA widget scaffold. Currently not functional in DALi C++. |

`widget` includes the checks covered by `widget-simple`, so testers usually only need the `widget` provider and viewer unless they specifically want the minimal sample.

## Build

### Build all samples

```bash
./build-all.sh                  # default: -A armv7l
./build-all.sh -A aarch64       # override architecture
./build-all.sh --clean-once     # extra gbs options are forwarded
```

The script runs `gbs build --include-all --packaging-dir <sample>/packaging` for every sample and stops on the first failure.

### Build a single sample

```bash
gbs build -A armv7l --include-all --packaging-dir samples/widget/widget-app/packaging
gbs build -A armv7l --include-all --packaging-dir samples/widget/widget-viewer/packaging
```

## Install & Run

Install the provider first, then the viewer, then launch the viewer:

```bash
tpk-backend --preload -y com.samsung.dali.widget
tpk-backend --preload -y com.samsung.dali.widget-viewer
app_launcher -s com.samsung.dali.widget-viewer
```

The provider process is spawned automatically when the viewer calls `AddWidget`.

## Test Checklist

### widget-simple

```bash
tpk-backend --preload -y com.samsung.dali.widget-simple
tpk-backend --preload -y com.samsung.dali.widget-simple-viewer
app_launcher -s com.samsung.dali.widget-simple-viewer
```

| # | Test | Expected |
|---|------|----------|
| S-1 | 앱 실행 | Red(class1) / Blue(class2) 위젯이 화면에 나란히 표시됨 |
| S-2 | Blue 위젯 자동 toggle | 2초 간격으로 Blue 위젯이 사라졌다 나타남을 반복 |
| S-3 | WidgetAdded/WidgetDeleted 로그 | `dlogutil DALI_WIDGET_TEST` 에서 `[VIEWER] WidgetAdded/WidgetDeleted` 출력 |
| S-4 | Back/Escape 키 | viewer 앱 정상 종료 |

### ★ widget

```bash
tpk-backend --preload -y com.samsung.dali.widget
tpk-backend --preload -y com.samsung.dali.widget-viewer
app_launcher -s com.samsung.dali.widget-viewer
```

| # | Test | Expected |
|---|------|----------|
| W-1 | 앱 실행 | Red 위젯과 Blue 위젯 표시, Red 위젯 pulse animation 동작 |
| W-2 | `2` 키 Blue 위젯 자동 toggle | `2` 키로 auto blue on/off 전환, on 상태에서 4초 간격으로 Blue 위젯 add/remove 반복 |
| W-3 | ContentInfo 업데이트 | 5초마다 viewer 로그에 `WidgetContentUpdated -> COUNT: N` 출력 |
| W-4 | 위젯 touch | provider widget 내부 색상 변경, touch count 증가 |
| W-5 | Arrow key | `3` 키로 Red focus, `4` 키로 Blue focus 전환 후 방향키 입력 시 해당 provider widget 내부 `MOVE` text가 좌우상하 이동 |
| W-6 | `1` 또는 Return 키 | Red 위젯 크기 변경, MessagePort로 provider label의 `Msg` 갱신 |
| W-7 | `F` 키 | viewer가 IPC로 fault command 전송, provider app 종료 |
| W-8 | fault 처리 | viewer가 `WidgetFaultedSignal` 또는 creation aborted를 수신하고 WidgetView hide + fault text 표시 |
| W-9 | Back/Escape 키 | viewer 앱 정상 종료 |

### widget-component

```bash
tpk-backend --preload -y com.samsung.dali.widget-app-component
tpk-backend --preload -y com.samsung.dali.widget-viewer-component
app_launcher -s com.samsung.dali.widget-viewer-component
```

DALi C++ public API에는 CBA 위젯 렌더링에 필요한 `WidgetComponent` helper가 아직 없다. 현재 scaffold는 `ComponentApplication` 진입과 package 구조 확인 용도이며, 실제 위젯 렌더링은 미지원이다.
