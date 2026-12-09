# API Reference

Base URL: `http://localhost:8080/api`.

All implemented routes use `GET`. The C++ server also answers `OPTIONS` requests for CORS and allows `http://localhost:5173`.

## `GET /health`

Used by: application shell status badges.

Returns server status and whether the dataset loaded.

```json
{"status":"ok","datasetLoaded":true}
```

If the dataset is unavailable, `message` is also included:

```json
{"status":"ok","datasetLoaded":false,"message":"Dataset file was not found: data/facebook_combined.txt"}
```

## `GET /stats`

Used by: Dashboard.

```json
{"datasetLoaded":true,"totalUsers":4039,"totalFriendshipEdges":88234}
```

The numeric values above are an example from the expected loaded SNAP dataset, not values hardcoded by the endpoint. With no dataset, counts are zero and a `message` field is included.

## `GET /users?limit=10&offset=0`

Used by: User Explorer.

| Parameter | Required | Rules |
| --- | --- | --- |
| `limit` | No | Integer from 1 to 100; default 20. |
| `offset` | No | Non-negative integer; default 0. |

```json
{"totalUsers":4039,"limit":3,"offset":0,"users":[{"userId":0,"friendCount":347},{"userId":1,"friendCount":17},{"userId":2,"friendCount":10}]}
```

The example reflects a verified local run with the supplied dataset. If the dataset is not loaded, the endpoint returns status 503 with `{"error":"Dataset is not loaded."}`. Invalid pagination returns 400.

## `GET /users/search?id=USER_ID`

Used by: User Explorer and Algorithm Comparison search forms.

`id` is required and must be an integer. A found example:

```json
{"userId":0,"found":true,"iterativeIndex":0,"recursiveIndex":0,"iterativeNanoseconds":1000,"recursiveNanoseconds":200,"friendCount":347}
```

Timing values are examples from one verified local run and will vary. An absent numeric ID still returns 200 with `found:false` and both indexes equal to `-1`. Missing or invalid `id` returns 400; missing dataset returns 503.

## `GET /benchmark`

Used by: Performance Analysis.

```json
{"unit":"nanoseconds","results":[{"inputSize":100,"iterativeAverageNanoseconds":11,"recursiveAverageNanoseconds":14}]}
```

This shortened example shows the response shape only. The endpoint returns every available configured input size, up to six. Values are freshly measured and vary per run. A missing dataset returns 503; a failed search-agreement verification returns 500.

## Other errors

An unmatched route returns a JSON 404 response: `{"error":"Endpoint not found."}`. The frontend API service displays backend `error` messages instead of substituting data.
