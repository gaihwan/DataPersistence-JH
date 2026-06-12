# Data Persistence PoC

C++로 작성한 데이터 영속성 실습 프로젝트입니다.  
인터페이스 기반 설계, JSON 파일 저장, gtest/gmock 단위 테스트를 포함합니다.

---

## 개발 환경

| 항목 | 내용 |
|------|------|
| IDE | Visual Studio 2022 |
| 언어 | C++17 |
| 플랫폼 | Windows x64 / Win32 |
| 테스트 프레임워크 | Google Test / Google Mock 1.11.0 (NuGet) |

---

## 빌드 및 실행

### Debug 모드 — 단위 테스트 실행

```
구성: Debug | x64
빌드 후 실행 → gtest 결과가 콘솔에 출력됩니다.
```

```
[==========] Running 15 tests from 3 test suites.
[  PASSED  ] 15 tests.
```

### Release 모드 — CLI UI 실행

```
구성: Release | x64
빌드 후 실행 → 대화형 메뉴가 시작됩니다.
```

```
=== Data Persistence PoC ===
1. Create
2. List all
3. Delete all
4. Exit
Select:
```

---

## CLI 사용법 (Release)

| 번호 | 기능 | 설명 |
|------|------|------|
| 1 | Create | 이름을 입력해 새 항목 추가 (공백 포함 가능) |
| 2 | List all | 저장된 항목 전체 출력 |
| 3 | Delete all | 저장된 항목 전체 삭제 |
| 4 | Exit | 프로그램 종료 |

### 실행 예시

```
=== Data Persistence PoC ===
1. Create
2. List all
3. Delete all
4. Exit
Select: 1
Name: hello world
Created.

Select: 1
Name: foo bar
Created.

Select: 2
[1] hello world
[2] foo bar

Select: 3
All items deleted.

Select: 4
```

### 데이터 저장 위치

실행 파일과 같은 디렉토리에 `data.json`으로 저장됩니다.  
앱을 종료 후 재실행해도 데이터가 유지됩니다.

```json
[
  {"id": 1, "name": "hello world"},
  {"id": 2, "name": "foo bar"}
]
```

---

## 프로젝트 구조

```
DataPersistence-JH/
├── Item.h               데이터 모델 (id, name)
├── IRepository.h        저장소 추상 인터페이스
├── Repository.h/cpp     인메모리 구현체 (테스트용)
├── FileRepository.h/cpp JSON 파일 영속 구현체 (Release용)
├── CLI.h/cpp            콘솔 UI
├── Tests.cpp            gtest/gmock 단위 테스트 (#ifdef _DEBUG)
└── main.cpp             Debug: 테스트 런너 / Release: CLI 진입점
```

### 클래스 관계

```
IRepository  (interface)
    ├── Repository      — std::vector 인메모리 저장
    ├── FileRepository  — JSON 파일 읽기/쓰기
    └── MockRepository  — gmock 자동 생성 (테스트 전용)

CLI — IRepository& 참조로 구현체에 독립적
```

---

## 테스트 목록 (Debug)

### RepositoryTest — 인메모리 동작 검증

| 테스트 | 내용 |
|--------|------|
| InitiallyEmpty | 초기 상태가 비어 있음 |
| AddSingleItem | 항목 추가 후 id/name 정확성 |
| AddMultipleItemsAssignsSequentialIds | 순차 ID 부여 |
| DeleteAllClearsItems | 전체 삭제 후 빈 목록 |
| IdResetsToOneAfterDeleteAll | 삭제 후 ID 1부터 재시작 |

### MockRepositoryTest — gmock 인터페이스 검증

| 테스트 | 내용 |
|--------|------|
| AddIsCalledWithCorrectName | add 호출 및 인자 검증 |
| GetAllReturnsInjectedItems | 반환값 주입 검증 |
| DeleteAllIsCalled | deleteAll 호출 검증 |

### FileRepositoryTest — JSON 파일 영속성 검증

| 테스트 | 내용 |
|--------|------|
| InitiallyEmptyWhenNoFile | 파일 없을 때 빈 목록 |
| PersistsItemAcrossReload | 재시작 후 데이터 유지 |
| PersistsMultipleItemsAcrossReload | 복수 항목 저장/로드 |
| DeleteAllPersistsAcrossReload | 전체 삭제 후 재시작 시 빈 목록 |
| IdContinuesAfterReload | 재시작 후 ID 연속 증가 |
| IdResetsAfterDeleteAllAndReload | 삭제 후 재시작 시 ID 1 재시작 |
| EscapesSpecialCharactersInName | `"` `\` 등 특수문자 이름 저장/복원 |
