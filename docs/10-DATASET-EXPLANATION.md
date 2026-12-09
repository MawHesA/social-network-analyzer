# Dataset Explanation

The project uses the [Stanford SNAP Facebook Ego Network dataset](https://snap.stanford.edu/data/ego-Facebook.html). The official direct download is [facebook_combined.txt.gz](https://snap.stanford.edu/data/facebook_combined.txt.gz).

## Local file

The project does not download or generate this file. After extracting the download, place it here:

```text
backend/data/facebook_combined.txt
```

The backend opens this exact relative path from the `backend` working directory.

## Format

Each valid line contains two integer user IDs separated by whitespace:

```text
0 1
0 2
1 2
```

This example only explains the format. It is not a generated replacement dataset.

Each line is treated as an undirected friendship edge. The dataset supplies numeric identifiers only; it does not provide names, usernames, profile images, follower counts, or user biographies.

## Loading behavior

For each readable line with two integers, the loader:

1. Adds each previously unseen ID to a fixed-array dataset record.
2. Increments the friendship count for both endpoints.
3. Increments the valid edge counter once.
4. Continues past malformed lines.
5. Stops with an error if the fixed user capacity is exceeded.

After reading the entire file, it applies Insertion Sort to IDs and their matching friendship counts. The backend exposes the count as `friendCount`; the frontend labels it “Friendship degree.” It must not be interpreted as a follower count.

## Actual locally verified load

With the supplied `facebook_combined.txt`, the backend reported 4,039 users and 88,234 friendship edges. Those are produced by the loader at runtime; they are not hardcoded as loaded results.

## Limitations

- The file is local and must be placed manually.
- The application does not display friend lists or edge visualization.
- It does not infer real-world identity from numeric IDs.
- `MAX_USERS` is 10,000; larger datasets can cause the loader to report a capacity error.
