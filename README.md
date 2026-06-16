# 🏭 STM32 기반 Modbus 통신 및 HMI 모니터링 시스템

## 📌 프로젝트 개요
STM32F411RE MCU와 FT232 모듈을 활용하여 Modbus RTU 기반 통신 기능을 구현하고, HMI 화면과 연동하여 장비의 상태를 실시간으로 모니터링하는 임베디드 제어 프로젝트입니다. 
단순한 모터 구동을 넘어, 산업 표준 통신 프로토콜 규격에 맞춘 PDU 명세서를 직접 설계하고 데이터를 맵핑하여 현업 수준의 통신 제어 역량을 검증하는 데 주안점을 두었습니다.

## 🛠 사용 기술 (Tech Stack)
- **MCU:** STM32F411RE (ARM Cortex-M4)
- **Language:** C / C++ (펌웨어 개발)
- **Communication:** UART, Modbus RTU Protocol
- **Software & Tools:** STM32CubeIDE, Comfile Studio (HMI 작화)

## ⚙️ 주요 기능 및 핵심 구현
1. **Modbus 프로토콜 구현**
   - Modbus Read Input Registers (Function Code 04) 루틴 직접 구현
   - 구조체 기반 MCU 내부 상태 데이터 관리 및 레지스터 맵핑
2. **HMI 모니터링 연동**
   - Comfile Studio를 활용한 HMI 화면 작화
   - HMI와 MCU 간 데이터 구조 표준화를 통한 실시간 데이터 파싱 및 시각화
3. **하드웨어 제어 및 예외 처리**
   - Photo Interrupter 센서 데이터 수집
   - 타이머 인터럽트를 활용한 디바운싱(Debouncing) 및 통신 딜레이 제어

## 📊 Modbus PDU 레지스터 명세서 (일부 발췌)
HMI 연동을 위해 정의한 주요 데이터 맵핑 구조입니다.

| Start Address | Length (bit) | Member Name | Description |
|:---:|:---:|:---|:---|
| `100` | 1 | `cb_fw_ver` | Control Board F/W Version (ex: 0x0101) |
| `101` | 1 | `cb_run_status` | Control Board running state (0: off, 1: on) |
| `101` | 1 | `cb_photo_status` |
