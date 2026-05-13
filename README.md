# Applied Data Structures Project - Event Processing & Statistics Engine

## 1) Overview

This project implements an event-processing backend using custom data structures and exposes it through HTTP APIs.

Core structures:
- `EventQueue` (priority queue with chunked/block storage)
- `FrequencyMap` (hash map with separate chaining)
- `TopKHeap` (min-heap for top-k frequencies)

Service features:
- Priority-based processing policy
- Batch processing (`process-n`)
- Retry policy for failures
- Dead-letter queue (DLQ)
- Idempotent event ingestion by `eventId`
- Resettable runtime state

## 2) Architecture Layers

- `include/` + `src/` data structures:
  - `EventQueue`, `FrequencyMap`, `TopKHeap`
- Service layer:
  - `include/EventAnalyticsApp.h`
  - `src/EventAnalyticsApp.cpp`
- API controller layer:
  - `include/EventApiController.h`
  - `src/EventApiController.cpp`
- Transport layer:
  - `app/server.cpp`

## 3) Build and Run (C++ HTTP Backend)

```bash
g++ -std=c++17 app/server.cpp src/EventQueue.cpp src/FrequencyMap.cpp src/TopKHeap.cpp src/EventAnalyticsApp.cpp src/EventApiController.cpp -Iinclude -o app/server
./app/server
```

Server address: `http://localhost:8080`

## 4) API Endpoints

- `POST /event`
  - Body: `{"id":1001,"type":"LOGIN","timestamp":1}`
  - Idempotent by `eventId` (`deduplicated` flag in response)
- `POST /process-one`
- `POST /process-all`
- `POST /process-n`
  - Body: `{"count":500000}`
- `POST /reset`
- `GET /summary`

## 5) Retry + DLQ Behavior

- `ERROR` events are retried up to `3` times.
- If retries are exhausted, the event is moved to DLQ.
- `/summary` includes processed, pending, failed counts, timeline, and dead-letter events.

## 6) Testing

```bash
g++ -std=c++17 tests/test_queue.cpp src/EventQueue.cpp -Iinclude -o /tmp/test_queue && /tmp/test_queue
g++ -std=c++17 tests/test_map.cpp src/FrequencyMap.cpp -Iinclude -o /tmp/test_map && /tmp/test_map
g++ -std=c++17 tests/test_heap.cpp src/TopKHeap.cpp -Iinclude -o /tmp/test_heap && /tmp/test_heap
g++ -std=c++17 tests/test_app.cpp src/EventQueue.cpp src/FrequencyMap.cpp src/TopKHeap.cpp src/EventAnalyticsApp.cpp -Iinclude -o /tmp/test_app && /tmp/test_app
```
