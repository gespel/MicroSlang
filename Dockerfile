FROM ubuntu:latest
LABEL authors="Sten"

WORKDIR "/app"

RUN apt update
RUN apt -y upgrade
RUN apt -y install gcc

COPY . .

ENTRYPOINT ["/app/build.sh"]