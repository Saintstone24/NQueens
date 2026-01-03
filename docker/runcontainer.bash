#!/usr/bin/env bash
cd ../
docker build -t homework-ai -f docker/Dockerfile .
docker run -it homework-ai
