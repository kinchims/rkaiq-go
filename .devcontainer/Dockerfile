ARG BASE_IMAGE=scratch
FROM ${BASE_IMAGE}
ADD core-image-base.tar.gz /

ADD https://go.dev/dl/go1.26.2.linux-arm64.tar.gz /tmp/
RUN mkdir -p /workspace/src
RUN mkdir -p /usr/local

RUN  tar -C /usr/local -xzf /tmp/go1.26.2.linux-arm64.tar.gz
RUN echo 'export PATH=$PATH:/usr/local/go/bin:$HOME/go/bin' >> ~/.bashrc
ENV PATH="/usr/local/go/bin:${PATH}"


CMD ["/bin/sh"]