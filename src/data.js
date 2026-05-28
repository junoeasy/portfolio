export const projects = [
  {
    id: 'uwb-cart',
    title: 'UWB 기반 자율주행 카트 개발',
    tag: '졸업작품',
    year: '2023',
    summary:
      '**UWB + LiDAR + ROS** 기반 실내 자율주행 카트 **구현**, **SLAM-경로계획-제어 파이프라인 완성**.',
    detail: {
      overview:
        '실내 물류 이송 시나리오를 가정해 자율주행 카트를 개발했습니다. **DWM1000 위치 인식**, **LiDAR 장애물 인식**, **SLAM 지도 생성**, **A* 경로계획**, **OpenCR 제어**를 하나의 주행 흐름으로 통합했습니다.',
      role: [
        '**DWM1000(UWB)** 연동 후 실내 좌표 기반 주행 로직을 실험',
        '**LiDAR 포인트클라우드 처리**(다운샘플링/ROI)와 장애물 인식 코드 구성',
        '**SLAM(Cartographer/GMapping)** 으로 지도 생성 후 Navigation 파이프라인 연결',
        '**A* 경로계획 토픽**(`/initialpose`, `/move_base_simple/goal`)과 OpenCR 제어 연동 테스트',
      ],
      result: [
        '**ROS 주행 스택**을 단계별로 구축해 재현 가능한 실행 절차를 문서화',
        '맵 생성부터 경로 추종까지 **End-to-End 실내 주행 데모** 구현',
        '좌표 프레임/맵 해상도/경로 생성 시간 병목을 **로그 기반 디버깅**으로 해결',
        '하드웨어와 소프트웨어를 함께 다루는 **통합 개발 경험** 확보',
      ],
      stack: [
        'ROS Noetic',
        'DWM1000 (UWB)',
        'LiDAR',
        'OpenCR',
        'Cartographer / GMapping',
        'A*',
        'C++',
        'Python',
      ],
      media: [
        {
          type: 'image',
          src: '/project-media/uwb-16-slam-screenshot-from-2023-04-11-21-09-03.png',
          caption: 'SLAM 지도 생성 결과',
        },
        {
          type: 'image',
          src: '/project-media/uwb-20-slam-screenshot-from-2023-04-28-22-24-01.png',
          caption: 'TF-TREE',
        },
        {
          type: 'image',
          src: '/project-media/uwb-28-astar-screenshot-from-2023-04-12-20-20-15.png',
          caption: 'RViz 화면',
        },
        {
          type: 'video',
          src: '/project-media/uwb-35-astar-astar-2023-05-29_23.49.13.mp4',
          caption: 'A* 기반 주행 데모 영상',
        },
        {
          type: 'video',
          src: '/project-media/uwb-37--20230920_034106.mp4',
          caption: '최종 시연 영상 1',
        },
        {
          type: 'video',
          src: '/project-media/uwb-38--img_6750.mp4',
          caption: '최종 시연 영상 2',
        },
        {
          type: 'video',
          src: '/project-media/uwb-39--img_6758.mp4',
          caption: '최종 시연 영상 3',
        },
      ],
    },
  },
  {
    id: 'jetank-logistics',
    title: '물류 팔레타이징/디팔레타이징 자동화',
    tag: 'SSAFY 관통 프로젝트 (최우수상)',
    year: '2025',
    summary:
      'Jetank를 **3자유도→5자유도(전자석 포함)**로 개조하고, **좌표변환+역기구학** 기반으로 팔레타이징/디팔레타이징 자동화를 구현했습니다.',
    detail: {
      overview:
        '영상처리·딥러닝 기반 인공지능 무인운반차량 프로젝트로, 기구 개조부터 제어·시뮬레이션 검증까지 통합 구현했습니다. 카메라 좌표를 로봇 좌표로 변환해 목표 위치를 추종하도록 설계했고, Gazebo Ignition 기반 디지털 트윈으로 실제 적용 전 동작을 반복 검증했습니다.',
      role: [
        'Jetank를 **3자유도에서 5자유도(전자석 포함)**로 개조',
        '**Jetank 제어 코드** 직접 개발 및 동작 시퀀스 설계',
        '카메라 좌표를 로봇 좌표계로 변환하고 **역기구학 기반 정밀 제어** 구현',
        'RC카 팔레트 중심 좌표 기준 **x/y/yaw 오프셋 적층 로직** 구현 (단일 기준 좌표 일반화)',
        'Gazebo Ignition에 개조 모델/컨베이어/전자석 동작을 구현한 **디지털 트윈 환경 구축**',
        '전자석 플러그인 부재 이슈를 **attach/detach 응용 알고리즘**으로 해결',
      ],
      result: [
        'SSAFY 1학기 관통 프로젝트 **최우수상** 수상',
        '기구·제어·비전·시뮬레이션을 통합한 **실동작 가능 수준의 자동화 시스템** 완성',
        '도구 제약(플러그인 부재) 상황에서도 우회 설계로 기능을 완성한 문제해결 경험 확보',
      ],
      stack: [
        'ROS2',
        'Gazebo Ignition',
        'C/C++',
        'Python',
        'Inverse Kinematics',
        'Coordinate Transform',
        'Palletizing Logic',
      ],
      media: [
        {
          type: 'image',
          src: '/project-media/jetank-ppt/slide5-image2.png',
          caption: '시스템 아키텍처 구조도',
        },
        {
          type: 'image',
          src: '/project-media/jetank-ppt/slide14-image13.png',
          caption: 'Jetank 개조 및 모델링',
        },
        {
          type: 'video',
          src: '/project-media/jetank-ppt/slide16-media2.mp4',
          caption: 'Jetank 동작 (Simulation)',
        },
        {
          type: 'video',
          src: '/project-media/jetank-ppt/slide19-media3.mp4',
          caption: 'RC Car 동작 (Simulation)',
        },
        {
          type: 'video',
          src: '/project-media/jetank-ppt/slide22-media4.mp4',
          caption: '통합 동작 (실물)',
        },
      ],
    },
  },
  {
    id: 'autoparking-control',
    title: '자율주차 및 주차 관제 시스템',
    tag: 'SSAFY 공통 프로젝트 (우수상)',
    year: '2025',
    summary:
      'RC카 **자율주차 + 주차 관제 시스템**을 통합 구현했습니다. Ackermann 특성에 맞춰 **Smac Hybrid(Dubins/Reeds-Shepp)** 기반 주차 알고리즘을 설계했습니다.',
    detail: {
      overview:
        '공통 프로젝트에서 자율주차와 관제 시스템을 함께 개발했습니다. 라이다 인식 한계를 보완하기 위해 주차칸 정보를 맵에 직접 반영했고, 목표 칸별 맵 전달 전략으로 좌표 기반 주차를 구현했습니다. RFID+MQTT로 입출차 이벤트를 DB에 반영해 관제 자동화까지 연결했습니다.',
      role: [
        '주차장 맵 매핑 및 주차칸 정보 설계 (라이다 한계 보완)',
        '목표 칸(A1 등) 주차 시 해당 칸만 진입 가능하도록 **맵 분기 전략** 구현',
        'ROS2 기반 Ackermann 주행에서 **Smac Hybrid** 적용',
        '전진은 **Dubins**, 후진주차는 **Reeds-Shepp** 모드로 전환하는 주차 알고리즘 설계',
        'RFID 리더기 + MQTT 통신으로 입출차 이벤트를 관제 DB에 반영',
        '프로젝트 후반 BE/FE/APP 오류 대응에 참여해 통합 안정화 지원',
        'Jetson Orin Nano 전원 이슈 원인(역전류) 분석 및 명세서 오류 수정/공유',
      ],
      result: [
        'SSAFY 공통 프로젝트 **우수상(2등)** 수상',
        '번호판 인식 없이 RFID 기반 입출차 자동 처리 구조 구현',
        '주차 알고리즘·관제·연동을 결합한 통합 시스템 완성',
        '하드웨어 명세 오류를 수정해 팀 단위 재발 리스크를 줄임',
      ],
      stack: [
        'ROS2',
        'Smac Hybrid Planner',
        'Ackermann',
        'Dubins / Reeds-Shepp',
        'RFID',
        'MQTT',
        'Web / App / DB Integration',
      ],
      media: [
        {
          type: 'image',
          src: '/project-media/autoparking-ppt/slide56-architecture-overview.png',
          caption: '자율주차/관제 아키텍처 개요',
        },
        {
          type: 'image',
          src: '/project-media/autoparking-ppt/slide60-mqtt-flow.png',
          caption: 'MQTT 기반 이벤트 연동 흐름',
        },
        {
          type: 'image',
          src: '/project-media/autoparking-ppt/slide38-dashboard.png',
          caption: '관제 대시보드 화면',
        },
      ],
    },
  },

]

export const stack = [
  '제어공학',
  '메카트로닉스',
  'Smart Factory',
  'Automation',
  'Logistics',
  'UWB',
  'Autonomous Driving',
  'System Integration',
]
