pipeline {
    agent { label 'k8 agent' }

    stages {
        stage('Check Environment') {
            steps {
                sh 'whoami'
                sh 'docker --version'
                sh 'aws --version'
                sh 'kubectl get nodes'
                sh 'aws sts get-caller-identity'
            }
        }
    }
}
