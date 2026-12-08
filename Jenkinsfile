pipeline {
    agent { label 'k8 agent' }

    stages {
        stage('Check Docker') {
            steps {
                sh 'docker ps'
            }
        }

        stage('Check ECR') {
            steps {
                sh '''
                aws ecr describe-repositories \
                --repository-names test-repository \
                --region eu-north-1
                '''
            }
        }
    }
}
