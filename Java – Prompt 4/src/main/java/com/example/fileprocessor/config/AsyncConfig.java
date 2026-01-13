package com.example.fileprocessor.config;

import org.springframework.beans.factory.annotation.Value;
import org.springframework.context.annotation.Bean;
import org.springframework.context.annotation.Configuration;
import org.springframework.scheduling.annotation.EnableAsync;
import org.springframework.scheduling.concurrent.ThreadPoolTaskExecutor;

import java.util.concurrent.Executor;

@Configuration
@EnableAsync
public class AsyncConfig {
    
    @Value("${file.executor.core-pool-size:3}")
    private int corePoolSize;
    
    @Value("${file.executor.max-pool-size:5}")
    private int maxPoolSize;
    
    @Value("${file.executor.queue-capacity:50}")
    private int queueCapacity;
    
    @Value("${file.executor.thread-name-prefix:file-processor-}")
    private String threadNamePrefix;
    
    @Bean(name = "fileProcessorExecutor")
    public Executor fileProcessorExecutor() {
        ThreadPoolTaskExecutor executor = new ThreadPoolTaskExecutor();
        executor.setCorePoolSize(corePoolSize);
        executor.setMaxPoolSize(maxPoolSize);
        executor.setQueueCapacity(queueCapacity);
        executor.setThreadNamePrefix(threadNamePrefix);
        executor.setWaitForTasksToCompleteOnShutdown(true);
        executor.setAwaitTerminationSeconds(60);
        executor.initialize();
        return executor;
    }
}
